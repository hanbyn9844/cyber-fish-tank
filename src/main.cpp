#include <Arduino.h>
#include <driver/gpio.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <time.h>
#include <Update.h>
#include <WebServer.h>
#include <WiFi.h>
#include <math.h>
#include <string.h>

#include "display_config.h"
#include "pet_sprites.h"
#include "scenes.h"
#include "web_ui.h"

#if __has_include("wifi_config.h")
#include "wifi_config.h"
#else
#include "wifi_config.example.h"
#endif

static constexpr int SCREEN_W = 240;
static constexpr int SCREEN_H = 240;
static constexpr int BTN_BOOT = 9; // ESP32-C3 SuperMini BOOT button
static constexpr int PIN_VIB  = 4; // SW-420 DO -> GPIO4

LGFX tft;
LGFX_Sprite canvas(&tft);
Preferences prefs;
WebServer server(80);

static constexpr int MAX_PETS = 6;

// Persisted per-pet record
struct SavedPet {
  uint8_t  species;
  uint8_t  color;
  uint16_t level;
  uint32_t exp;
  float    hunger;
  char     name[24];
};

// Runtime pet entity
struct PetRuntime {
  SavedPet info;
  float x, y;
  float vx, vy;
  float targetY;
  bool facingRight;
  uint32_t animTimer;
  uint8_t frame;
  uint32_t happyUntil;
  uint32_t scaredUntil;
  uint8_t  scareLevel; // 1 = normal startle, 2 = 3-tap super startle (2x speed)
};

struct TankState {
  uint8_t rotation   = 4;
  bool    invert     = true;
  uint8_t brightness = 220;
  uint8_t scene      = SCENE_STREAM;
  bool    airPump    = true;
  bool    showClock  = true;
  float   oxygen     = 88.0f;
  uint8_t petCount   = 0;
} state;

PetRuntime pets[MAX_PETS];

struct Pellet {
  bool active;
  float x, y;
  float vy;
};
static constexpr int MAX_PELLETS = 20;
Pellet pellets[MAX_PELLETS];

struct Bubble {
  float x, y;
  float speed;
  uint8_t radius;
};
static constexpr int MAX_BUBBLES = 18;
Bubble bubbles[MAX_BUBBLES];

struct Sparkle {
  bool active;
  float x, y;
  uint32_t expireAt;
};
static constexpr int MAX_SPARKLES = 8;
Sparkle sparkles[MAX_SPARKLES];

uint32_t hudUntil = 0;
String hudMessage = "";
uint32_t lastSaveMs = 0;
uint32_t lastSimTickMs = 0;
volatile bool vibTriggered = false;
uint32_t lastTapFeedMs = 0;

String staSsid = "";
String staPass = "";
bool wifiEnabled = true;
bool webServerStarted = false;
bool staConnecting = false;
bool staConnected = false;
bool apFallbackStarted = false;
uint32_t staStartMs = 0;

// Weather state (Nanhai, Foshan: 23.03N, 113.14E)
bool hasWeather = false;
float weatherTemp = 0.0f;
int weatherCode = 0;
uint32_t lastWeatherMs = 0;
uint32_t weatherRetryAt = 0;

void enableWifi();
void disableWifi();
void toggleWifi();
void startFallbackAP();
void setupWebServer();

void IRAM_ATTR onVibrationISR() {
  vibTriggered = true;
}

void initPetMotion(int idx) {
  PetRuntime& p = pets[idx];
  p.x = random(36, SCREEN_W - 36);
  p.y = random(48, SCREEN_H - 48);
  p.targetY = p.y;
  p.facingRight = (idx % 2 == 0);
  p.vx = p.facingRight ? 0.8f : -0.8f;
  p.vy = 0.0f;
  p.animTimer = 0;
  p.frame = idx & 1;
  p.happyUntil = 0;
  p.scaredUntil = 0;
  p.scareLevel = 1;
}

void addDefaultPets() {
  state.petCount = 3;
  const uint8_t defSp[3]  = { SP_GOLDFISH, SP_JELLYFISH, SP_TURTLE };
  const uint8_t defCol[3] = { COL_NATURAL, COL_NATURAL,  COL_NATURAL };
  for (int i = 0; i < 3; ++i) {
    pets[i].info.species = defSp[i];
    pets[i].info.color   = defCol[i];
    pets[i].info.level   = 1;
    pets[i].info.exp     = 0;
    pets[i].info.hunger  = 80.0f;
    strncpy(pets[i].info.name, getSpeciesName(defSp[i]), sizeof(pets[i].info.name) - 1);
    pets[i].info.name[sizeof(pets[i].info.name) - 1] = '\0';
    initPetMotion(i);
  }
}

void saveState() {
  prefs.putUChar("rot", state.rotation);
  prefs.putBool("inv", state.invert);
  prefs.putUChar("bri", state.brightness);
  prefs.putUChar("scn", state.scene);
  prefs.putBool("air", state.airPump);
  prefs.putBool("clk", state.showClock);
  prefs.putFloat("oxy", state.oxygen);
  prefs.putUChar("cnt", state.petCount);
  SavedPet buf[MAX_PETS];
  for (int i = 0; i < state.petCount; ++i) buf[i] = pets[i].info;
  if (state.petCount > 0) {
    prefs.putBytes("pets", buf, sizeof(SavedPet) * state.petCount);
  }
}

void loadState() {
  state.rotation   = prefs.getUChar("rot", 4);
  state.invert     = prefs.getBool("inv", true);
  state.brightness = prefs.getUChar("bri", 220);
  state.scene      = prefs.getUChar("scn", SCENE_STREAM);
  state.airPump    = prefs.getBool("air", true);
  state.showClock  = prefs.getBool("clk", true);
  state.oxygen     = prefs.getFloat("oxy", 88.0f);
  state.petCount   = prefs.getUChar("cnt", 0);
  staSsid          = prefs.getString("ssid", DEFAULT_WIFI_SSID);
  staPass          = prefs.getString("pass", DEFAULT_WIFI_PASS);
  wifiEnabled      = prefs.getBool("wfen", true);

  if (state.rotation > 7) state.rotation = 4;
  if (state.brightness < 20) state.brightness = 20;
  if (state.scene >= SCENE_COUNT) state.scene = SCENE_STREAM;

  if (state.petCount > 0 && state.petCount <= MAX_PETS) {
    SavedPet buf[MAX_PETS];
    size_t len = prefs.getBytes("pets", buf, sizeof(SavedPet) * state.petCount);
    if (len == sizeof(SavedPet) * state.petCount) {
      for (int i = 0; i < state.petCount; ++i) {
        pets[i].info = buf[i];
        if (pets[i].info.species >= SP_COUNT) pets[i].info.species = SP_GOLDFISH;
        if (pets[i].info.color >= COL_COUNT) pets[i].info.color = COL_NATURAL;
        pets[i].info.name[sizeof(pets[i].info.name) - 1] = '\0';
        initPetMotion(i);
      }
      return;
    }
  }
  addDefaultPets();
}

void applyDisplaySettings() {
  tft.setRotation(state.rotation);
  tft.invertDisplay(state.invert);
  tft.setBrightness(state.brightness);
}

void showHud(const String& msg, uint32_t durationMs = 2400) {
  hudMessage = msg;
  hudUntil = millis() + durationMs;
}

void dropFood(int count = 0) {
  if (count <= 0) count = random(3, 6); // 3~5 random pellets
  int dropped = 0;
  for (int i = 0; i < MAX_PELLETS && dropped < count; ++i) {
    if (!pellets[i].active) {
      pellets[i].active = true;
      pellets[i].x = random(36, SCREEN_W - 36);
      pellets[i].y = random(16, 24);
      pellets[i].vy = 0.45f + (random(0, 20) / 100.0f);
      dropped++;
    }
  }
  showHud("Fed x" + String(dropped) + "!");
}

void spawnSparkle(float x, float y) {
  for (int i = 0; i < MAX_SPARKLES; ++i) {
    if (!sparkles[i].active) {
      sparkles[i].active = true;
      sparkles[i].x = x;
      sparkles[i].y = y;
      sparkles[i].expireAt = millis() + 700;
      return;
    }
  }
}

void initEnvironment() {
  for (int i = 0; i < MAX_PELLETS; ++i) pellets[i].active = false;
  for (int i = 0; i < MAX_SPARKLES; ++i) sparkles[i].active = false;
  for (int i = 0; i < MAX_BUBBLES; ++i) {
    bubbles[i].x = random(14, SCREEN_W - 14);
    bubbles[i].y = random(20, SCREEN_H - 10);
    bubbles[i].speed = 0.45f + (random(0, 50) / 100.0f);
    bubbles[i].radius = random(1, 4);
  }
}

void updateSimulation(uint32_t now) {
  // Periodic oxygen & hunger update (every 10 seconds)
  if (now - lastSimTickMs > 10000) {
    lastSimTickMs = now;
    if (state.airPump) {
      state.oxygen = min(100.0f, state.oxygen + 1.5f);
    } else {
      state.oxygen = max(10.0f, state.oxygen - 0.8f);
    }
    for (int i = 0; i < state.petCount; ++i) {
      pets[i].info.hunger = max(0.0f, pets[i].info.hunger - 0.3f);
    }
  }

  // Update bubbles (more & faster when air pump is ON)
  int activeBubbles = state.airPump ? MAX_BUBBLES : 6;
  float speedMul = state.airPump ? 1.35f : 0.75f;
  for (int i = 0; i < activeBubbles; ++i) {
    bubbles[i].y -= bubbles[i].speed * speedMul;
    bubbles[i].x += sinf(now * 0.004f + i) * 0.22f;
    if (bubbles[i].y < 6) {
      bubbles[i].y = SCREEN_H - random(8, 22);
      bubbles[i].x = random(14, SCREEN_W - 14);
    }
  }

  // Update pellets
  for (int i = 0; i < MAX_PELLETS; ++i) {
    if (!pellets[i].active) continue;
    pellets[i].y += pellets[i].vy;
    pellets[i].x += sinf(now * 0.006f + i) * 0.15f;
    if (pellets[i].y > SCREEN_H - 12) {
      pellets[i].active = false;
    }
  }

  // Update sparkles
  for (int i = 0; i < MAX_SPARKLES; ++i) {
    if (sparkles[i].active) {
      sparkles[i].y -= 0.45f;
      if (now > sparkles[i].expireAt) sparkles[i].active = false;
    }
  }

  // Update each pet
  for (int i = 0; i < state.petCount; ++i) {
    PetRuntime& p = pets[i];

    if (now < p.scaredUntil) {
      float dartSpeed = (p.scareLevel >= 2) ? 6.0f : 2.8f;
      int flipChance = (p.scareLevel >= 2) ? 7 : 14;
      if (random(0, flipChance) == 0) p.facingRight = !p.facingRight;
      p.vx = p.facingRight ? dartSpeed : -dartSpeed;
      p.vy = sinf(now * ((p.scareLevel >= 2) ? 0.08f : 0.04f) + i * 2.3f) * ((p.scareLevel >= 2) ? 3.2f : 2.0f);
    } else {
      // Chase nearest pellet once it falls into view (y >= 52)
      int bestPellet = -1;
      float bestDist = 1e9f;
      for (int k = 0; k < MAX_PELLETS; ++k) {
        if (!pellets[k].active || pellets[k].y < 52.0f) continue;
        float dx = pellets[k].x - p.x;
        float dy = pellets[k].y - p.y;
        float d2 = dx * dx + dy * dy;
        if (d2 < bestDist) {
          bestDist = d2;
          bestPellet = k;
        }
      }

      if (bestPellet >= 0) {
        float dx = pellets[bestPellet].x - p.x;
        float dy = pellets[bestPellet].y - p.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < 15.0f) {
          pellets[bestPellet].active = false;
          p.happyUntil = now + 1100;
          spawnSparkle(p.x, p.y - 16);
          p.info.hunger = min(100.0f, p.info.hunger + 12.0f);
          p.info.exp += 10;
          if (p.info.exp >= 50) {
            p.info.exp -= 50;
            p.info.level++;
            showHud(String(p.info.name) + " Lv." + String(p.info.level) + "!", 2800);
          }
        } else {
          float chaseSpeed = 1.65f;
          p.vx = (dx / dist) * chaseSpeed;
          p.vy = (dy / dist) * chaseSpeed;
          p.facingRight = (p.vx >= 0);
        }
      } else {
        float baseSpeed = 0.55f + (i % 3) * 0.18f;
        if (p.info.species == SP_JELLYFISH) baseSpeed = 0.38f;
        p.vx = p.facingRight ? baseSpeed : -baseSpeed;
        if (random(0, 200) == 0) {
          p.targetY = random(45, SCREEN_H - 48);
        }
        p.vy = (p.targetY - p.y) * 0.02f + sinf(now * 0.003f + i * 1.9f) * 0.25f;
      }
    }

    p.x += p.vx;
    p.y += p.vy;

    if (p.x < 34) {
      p.x = 34;
      p.facingRight = true;
    } else if (p.x > SCREEN_W - 34) {
      p.x = SCREEN_W - 34;
      p.facingRight = false;
    }
    if (p.y < 42) p.y = 42;
    if (p.y > SCREEN_H - 48) p.y = SCREEN_H - 48;

    uint32_t animInterval = (now < p.scaredUntil || now < p.happyUntil) ? 100 : 220;
    if (now - p.animTimer > animInterval) {
      p.animTimer = now;
      p.frame ^= 1;
    }
  }

  if (now - lastSaveMs > 30000) {
    lastSaveMs = now;
    saveState();
  }
}

void renderFrame(uint32_t now) {
  canvas.fillScreen(0x0000);

  // Scene scenery
  drawSceneBackground(canvas, state.scene, now);

  // Bubbles
  int activeBubbles = state.airPump ? MAX_BUBBLES : 6;
  for (int i = 0; i < activeBubbles; ++i) {
    canvas.drawCircle((int)bubbles[i].x, (int)bubbles[i].y, bubbles[i].radius, 0x5DFF);
  }

  // Pellets
  for (int i = 0; i < MAX_PELLETS; ++i) {
    if (!pellets[i].active) continue;
    canvas.fillCircle((int)pellets[i].x, (int)pellets[i].y, 2, 0xFD20);
  }

  // Pets
  for (int i = 0; i < state.petCount; ++i) {
    const PetRuntime& p = pets[i];
    drawPetSprite(canvas, (int)p.x, (int)p.y, p.info.species, p.info.color, p.frame, p.facingRight, 2);
  }

  // Sparkles
  for (int i = 0; i < MAX_SPARKLES; ++i) {
    if (!sparkles[i].active) continue;
    int sx = (int)sparkles[i].x;
    int sy = (int)sparkles[i].y;
    canvas.fillCircle(sx - 2, sy, 2, 0xF81F);
    canvas.fillCircle(sx + 2, sy, 2, 0xF81F);
    canvas.fillTriangle(sx - 4, sy + 1, sx + 4, sy + 1, sx, sy + 5, 0xF81F);
  }

  if (now < hudUntil) {
    canvas.fillRoundRect(22, 16, SCREEN_W - 44, 22, 6, 0x18E3);
    canvas.setTextColor(0xFFFF);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextSize(1);
    canvas.drawString(hudMessage, SCREEN_W / 2, 27);
  } else if (state.showClock) {
    // Minimalist holographic clock + weather widget inside 2.54cm prism safe area
    struct tm ti;
    if (getLocalTime(&ti, 0)) {
      char tbuf[8];
      snprintf(tbuf, sizeof(tbuf), "%02d:%02d", ti.tm_hour, ti.tm_min);
      canvas.setTextColor(0xE7FF);
      canvas.setTextDatum(TL_DATUM);
      canvas.setTextSize(2);
      canvas.drawString(tbuf, 22, 18);
      canvas.setTextSize(1);
    }
    if (hasWeather) {
      // Mini weather icon inside safe margin
      int ix = 148, iy = 25;
      if (weatherCode == 0) {
        canvas.fillCircle(ix, iy, 4, 0xFFE0); // Sun
      } else if (weatherCode <= 3) {
        canvas.fillCircle(ix - 2, iy + 1, 3, 0xBDF7);
        canvas.fillCircle(ix + 2, iy + 1, 3, 0xBDF7);
        canvas.fillCircle(ix, iy - 1, 3, 0xFFFF); // Cloud
      } else if ((weatherCode >= 51 && weatherCode <= 67) || (weatherCode >= 80 && weatherCode <= 82)) {
        canvas.fillCircle(ix, iy - 1, 3, 0x9CD3);
        canvas.drawPixel(ix - 2, iy + 4, 0x07FF);
        canvas.drawPixel(ix + 2, iy + 4, 0x07FF); // Rain
      } else {
        canvas.fillCircle(ix, iy, 3, 0xFD20);
      }

      const char* wlbl = "Clear";
      if (weatherCode >= 1 && weatherCode <= 3) wlbl = "Cloud";
      else if (weatherCode == 45 || weatherCode == 48) wlbl = "Fog";
      else if ((weatherCode >= 51 && weatherCode <= 67) || (weatherCode >= 80 && weatherCode <= 82)) wlbl = "Rain";
      else if (weatherCode >= 71 && weatherCode <= 86) wlbl = "Snow";
      else if (weatherCode >= 95) wlbl = "Storm";

      char wbuf[20];
      snprintf(wbuf, sizeof(wbuf), "%dC %s", (int)roundf(weatherTemp), wlbl);
      canvas.setTextColor(0xFFE0);
      canvas.setTextDatum(TR_DATUM);
      canvas.setTextSize(1);
      canvas.drawString(wbuf, SCREEN_W - 22, 22);
    }
  }

  canvas.pushSprite(0, 0);
}

void handleButton(uint32_t now) {
  static bool wasPressed = false;
  static uint32_t pressStart = 0;
  static uint8_t holdStage = 0; // 0: click, 1: >=1.2s rot, 2: >=5s wifi, 3: >=8s AP
  static bool pendingSingleClick = false;
  static uint32_t lastRelease = 0;

  bool pressed = (digitalRead(BTN_BOOT) == LOW);
  if (pressed && !wasPressed) {
    wasPressed = true;
    pressStart = now;
    holdStage = 0;
  } else if (pressed && wasPressed) {
    uint32_t held = now - pressStart;
    if (held >= 8000 && holdStage < 3) {
      holdStage = 3;
      pendingSingleClick = false;
      showHud(apFallbackStarted ? "Release: AP OFF" : "Release: AP ON", 2000);
    } else if (held >= 5000 && held < 8000 && holdStage < 2) {
      holdStage = 2;
      pendingSingleClick = false;
      showHud(wifiEnabled ? "Rel:WiFi OFF | 8s:AP" : "Rel:WiFi ON | 8s:AP", 3000);
    } else if (held >= 1200 && held < 5000 && holdStage < 1) {
      holdStage = 1;
      pendingSingleClick = false;
      showHud("Rel:Rot | 5s:WiFi", 3800);
    }
  } else if (!pressed && wasPressed) {
    wasPressed = false;
    uint32_t held = now - pressStart;
    if (held >= 8000) {
      if (apFallbackStarted) {
        disableWifi();
      } else {
        wifiEnabled = true;
        staConnecting = false;
        staConnected = false;
        startFallbackAP();
        setupWebServer();
      }
    } else if (held >= 5000) {
      toggleWifi();
    } else if (held >= 1200) {
      state.rotation = (state.rotation + 1) % 8;
      applyDisplaySettings();
      saveState();
      showHud("Prism Rot: " + String(state.rotation));
    } else if (held > 30) {
      if (pendingSingleClick && (now - lastRelease < 350)) {
        pendingSingleClick = false;
        state.scene = (state.scene + 1) % SCENE_COUNT;
        saveState();
        showHud("Scene #" + String(state.scene + 1));
      } else {
        pendingSingleClick = true;
        lastRelease = now;
      }
    }
  }

  if (pendingSingleClick && !wasPressed && (now - lastRelease >= 350)) {
    pendingSingleClick = false;
    dropFood();
  }
}

void handleVibration(uint32_t now) {
  static uint32_t lastVibMs = 0;
  static uint8_t  tapCount = 0;
  static uint32_t feedPendingAt = 0;

  // Execute delayed double-tap feed if 0.5s passed without a 3rd tap
  if (feedPendingAt > 0 && now >= feedPendingAt) {
    feedPendingAt = 0;
    tapCount = 0;
    if (now - lastTapFeedMs >= 2000) { // At least 2s between double-tap feeds
      lastTapFeedMs = now;
      dropFood();
      saveState();
    }
  }

  // Reset single tap if no 2nd tap within 850ms
  if (tapCount == 1 && (now - lastVibMs > 850)) {
    tapCount = 0;
  }
  if (tapCount >= 3 && (now - lastVibMs > 1200)) {
    tapCount = 0;
  }

  if (!vibTriggered) return;
  vibTriggered = false;

  if (now - lastVibMs < 250) return; // 250ms debounce to prevent 1 bump -> 2 taps
  lastVibMs = now;

  if (tapCount < 10) tapCount++;

  if (tapCount == 1) {
    for (int i = 0; i < state.petCount; ++i) {
      pets[i].scareLevel = 1;
      pets[i].scaredUntil = now + 550;
      pets[i].facingRight = (random(0, 2) == 0);
      pets[i].targetY = random(42, SCREEN_H - 48);
    }
  } else if (tapCount == 2) {
    // Wait 0.5s before dropping food in case a 3rd tap comes in
    feedPendingAt = now + 500;
    for (int i = 0; i < state.petCount; ++i) {
      pets[i].scareLevel = 1;
      pets[i].scaredUntil = now + 700;
    }
  } else {
    // 3+ taps: cancel food drop, 2x speed super-scare for 2.5s
    feedPendingAt = 0;
    for (int i = 0; i < state.petCount; ++i) {
      pets[i].scareLevel = 2;
      pets[i].scaredUntil = now + 2500;
      pets[i].facingRight = (random(0, 2) == 0);
      pets[i].targetY = random(36, SCREEN_H - 46);
    }
  }
}

String escapeJson(const char* s) {
  String out;
  for (; *s; ++s) {
    if (*s == '"' || *s == '\\') out += '\\';
    out += *s;
  }
  return out;
}

void setupWebServer() {
  if (webServerStarted) {
    server.begin();
    return;
  }
  webServerStarted = true;
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", INDEX_HTML);
  });

  server.on("/api/state", HTTP_GET, []() {
    String j = "{";
    j += "\"rot\":" + String(state.rotation);
    j += ",\"inv\":" + String(state.invert ? "true" : "false");
    j += ",\"bri\":" + String(state.brightness);
    j += ",\"sc\":" + String(state.scene);
    j += ",\"air\":" + String(state.airPump ? "true" : "false");
    j += ",\"clk\":" + String(state.showClock ? "true" : "false");
    j += ",\"hasW\":" + String(hasWeather ? "true" : "false");
    j += ",\"wt\":" + String(weatherTemp, 1);
    j += ",\"wc\":" + String(weatherCode);
    j += ",\"oxy\":" + String(state.oxygen, 1);
    String ipStr = staConnected ? WiFi.localIP().toString() : "AP 192.168.4.1";
    j += ",\"ip\":\"" + ipStr + "\"";
    j += ",\"pets\":[";
    for (int i = 0; i < state.petCount; ++i) {
      if (i > 0) j += ",";
      const SavedPet& sp = pets[i].info;
      j += "{\"n\":\"" + escapeJson(sp.name) + "\"";
      j += ",\"sp\":" + String(sp.species);
      j += ",\"col\":" + String(sp.color);
      j += ",\"lv\":" + String(sp.level);
      j += ",\"exp\":" + String(sp.exp);
      j += ",\"hun\":" + String(sp.hunger, 1) + "}";
    }
    j += "]}";
    server.send(200, "application/json", j);
  });

  server.on("/api/feed", HTTP_GET, []() {
    dropFood();
    saveState();
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/air", HTTP_GET, []() {
    state.airPump = !state.airPump;
    saveState();
    showHud(state.airPump ? "Air Pump: ON" : "Air Pump: OFF");
    server.send(200, "text/plain", state.airPump ? "1" : "0");
  });

  server.on("/api/pet/add", HTTP_GET, []() {
    if (state.petCount >= MAX_PETS) {
      server.send(400, "text/plain", "鱼缸已满（最多6只），请先放生一只");
      return;
    }
    uint8_t sp = (uint8_t)constrain(server.arg("sp").toInt(), 0, SP_COUNT - 1);
    uint8_t col = (uint8_t)constrain(server.arg("col").toInt(), 0, COL_COUNT - 1);
    String nm = server.arg("name");
    nm.trim();
    if (nm.length() == 0) nm = getSpeciesName(sp);

    int idx = state.petCount++;
    pets[idx].info.species = sp;
    pets[idx].info.color = col;
    pets[idx].info.level = 1;
    pets[idx].info.exp = 0;
    pets[idx].info.hunger = 85.0f;
    strncpy(pets[idx].info.name, nm.c_str(), sizeof(pets[idx].info.name) - 1);
    pets[idx].info.name[sizeof(pets[idx].info.name) - 1] = '\0';
    initPetMotion(idx);
    saveState();
    showHud("Added: " + nm);
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/pet/interact", HTTP_GET, []() {
    int idx = server.arg("i").toInt();
    if (idx >= 0 && idx < state.petCount) {
      pets[idx].happyUntil = millis() + 1200;
      pets[idx].info.exp += 5;
      if (pets[idx].info.exp >= 50) {
        pets[idx].info.exp -= 50;
        pets[idx].info.level++;
      }
      spawnSparkle(pets[idx].x, pets[idx].y - 16);
      saveState();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/pet/rename", HTTP_GET, []() {
    int idx = server.arg("i").toInt();
    String nm = server.arg("name");
    nm.trim();
    if (idx >= 0 && idx < state.petCount && nm.length() > 0) {
      strncpy(pets[idx].info.name, nm.c_str(), sizeof(pets[idx].info.name) - 1);
      pets[idx].info.name[sizeof(pets[idx].info.name) - 1] = '\0';
      saveState();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/pet/remove", HTTP_GET, []() {
    int idx = server.arg("i").toInt();
    if (idx >= 0 && idx < state.petCount && state.petCount > 1) {
      for (int j = idx; j < state.petCount - 1; ++j) {
        pets[j] = pets[j + 1];
      }
      state.petCount--;
      saveState();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/ysy", HTTP_GET, []() {
    const uint8_t ysySp[5] = { SP_TIANLU, SP_BIXIE, SP_SIBUXIANG, SP_TUBAOSHU, SP_TUYE };
    state.petCount = 5;
    for (int i = 0; i < 5; ++i) {
      pets[i].info.species = ysySp[i];
      pets[i].info.color = COL_NATURAL;
      pets[i].info.level = 1;
      pets[i].info.exp = 0;
      pets[i].info.hunger = 90.0f;
      strncpy(pets[i].info.name, getSpeciesName(ysySp[i]), sizeof(pets[i].info.name) - 1);
      pets[i].info.name[sizeof(pets[i].info.name) - 1] = '\0';
      initPetMotion(i);
    }
    saveState();
    showHud("YouShouYan All-Stars!");
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/scene", HTTP_GET, []() {
    uint8_t id = (uint8_t)constrain(server.arg("id").toInt(), 0, SCENE_COUNT - 1);
    state.scene = id;
    saveState();
    showHud("Scene #" + String(id + 1));
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/rot", HTTP_GET, []() {
    state.rotation = (state.rotation + 1) % 8;
    applyDisplaySettings();
    saveState();
    showHud("Prism Rot: " + String(state.rotation));
    server.send(200, "text/plain", String(state.rotation));
  });

  server.on("/api/inv", HTTP_GET, []() {
    state.invert = !state.invert;
    applyDisplaySettings();
    saveState();
    showHud(state.invert ? "Invert: ON" : "Invert: OFF");
    server.send(200, "text/plain", state.invert ? "1" : "0");
  });

  server.on("/api/clk", HTTP_GET, []() {
    state.showClock = !state.showClock;
    saveState();
    showHud(state.showClock ? "Clock: ON" : "Clock: OFF");
    server.send(200, "text/plain", state.showClock ? "1" : "0");
  });

  server.on("/api/bri", HTTP_GET, []() {
    if (server.hasArg("v")) {
      state.brightness = (uint8_t)constrain(server.arg("v").toInt(), 20, 255);
      applyDisplaySettings();
      saveState();
    }
    server.send(200, "text/plain", String(state.brightness));
  });

  server.on("/api/wifi", HTTP_GET, []() {
    String s = server.arg("ssid");
    String p = server.arg("pass");
    s.trim();
    if (s.length() > 0) {
      staSsid = s;
      staPass = p;
      prefs.putString("ssid", staSsid);
      prefs.putString("pass", staPass);
      server.send(200, "text/plain", "OK");
      delay(200);
      ESP.restart();
    } else {
      server.send(400, "text/plain", "Empty SSID");
    }
  });

  server.on("/api/ota", HTTP_POST, []() {
    bool ok = !Update.hasError();
    server.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");
    if (ok) {
      delay(400);
      ESP.restart();
    }
  }, []() {
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      canvas.fillScreen(0x0000);
      canvas.setTextColor(0x5CE0);
      canvas.setTextDatum(MC_DATUM);
      canvas.drawString("OTA Updating...", SCREEN_W / 2, SCREEN_H / 2);
      canvas.pushSprite(0, 0);
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (!Update.end(true)) {
        Update.printError(Serial);
      }
    }
  });

  server.begin();
}

void startFallbackAP() {
  if (apFallbackStarted) return;
  apFallbackStarted = true;
  WiFi.mode(WIFI_AP);
  delay(100);
  WiFi.setTxPower(WIFI_POWER_11dBm);
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  bool apOk = WiFi.softAP("CyberFish-Tank", "12345678", 1, 0, 4);
  showHud(apOk ? "AP: CyberFish-Tank" : "WiFi AP Failed!", 4000);
}

void enableWifi() {
  wifiEnabled = true;
  prefs.putBool("wfen", true);
  apFallbackStarted = false;
  staConnected = false;
  WiFi.persistent(false);
  if (staSsid.length() > 0) {
    WiFi.mode(WIFI_STA);
    delay(100);
    WiFi.setTxPower(WIFI_POWER_11dBm);
    WiFi.setAutoReconnect(true);
    WiFi.begin(staSsid.c_str(), staPass.c_str());
    staConnecting = true;
    staStartMs = millis();
    showHud("Connecting WiFi...", 3000);
  } else {
    startFallbackAP();
  }
}

void disableWifi() {
  wifiEnabled = false;
  prefs.putBool("wfen", false);
  staConnecting = false;
  staConnected = false;
  apFallbackStarted = false;
  MDNS.end();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  showHud("WiFi: OFF (Power Save)", 2600);
}

void toggleWifi() {
  if (wifiEnabled) {
    disableWifi();
  } else {
    enableWifi();
    setupWebServer();
  }
}

void fetchWeather() {
  WiFiClient client;
  client.setTimeout(2500);
  if (!client.connect("api.open-meteo.com", 80)) return;

  client.print(
    "GET /v1/forecast?latitude=23.03&longitude=113.14&current_weather=true HTTP/1.0\r\n"
    "Host: api.open-meteo.com\r\n"
    "Connection: close\r\n\r\n"
  );

  uint32_t t0 = millis();
  while (client.connected() && !client.available() && (millis() - t0 < 2500)) {
    delay(5);
  }
  String body = "";
  while (client.available() || client.connected()) {
    while (client.available()) {
      body += (char)client.read();
    }
    if (!client.connected()) break;
    delay(2);
  }
  client.stop();

  int cwIdx = body.indexOf("\"current_weather\":");
  if (cwIdx < 0) return;
  String sub = body.substring(cwIdx);
  int tIdx = sub.indexOf("\"temperature\":");
  int cIdx = sub.indexOf("\"weathercode\":");
  if (tIdx >= 0 && cIdx >= 0) {
    weatherTemp = sub.substring(tIdx + 14).toFloat();
    weatherCode = sub.substring(cIdx + 14).toInt();
    hasWeather = true;
  }
}

void handleWifi(uint32_t now) {
  if (!wifiEnabled) return;
  if (staConnecting) {
    if (WiFi.status() == WL_CONNECTED) {
      staConnecting = false;
      staConnected = true;
      MDNS.begin("cyberfish");
      configTime(8 * 3600, 0, "ntp.aliyun.com", "pool.ntp.org");
      weatherRetryAt = now + 2500;
      showHud("IP: " + WiFi.localIP().toString(), 5000);
    } else if (now - staStartMs > 15000) {
      staConnecting = false;
      showHud("WiFi Not Found", 3000);
    }
  } else if (staConnected) {
    if ((weatherRetryAt > 0 && now >= weatherRetryAt) ||
        (hasWeather && (now - lastWeatherMs >= 1800000UL))) {
      weatherRetryAt = 0;
      lastWeatherMs = now;
      fetchWeather();
      if (!hasWeather) weatherRetryAt = now + 60000;
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial0.end(); // Release UART0 on GPIO20/21
  pinMode(BTN_BOOT, INPUT_PULLUP);
  pinMode(PIN_VIB, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(PIN_VIB), onVibrationISR, RISING);

  prefs.begin("cyberfish2", false);
  loadState();

  // Release UART0/strapping IOMUX on GPIO20, GPIO21, GPIO1, GPIO0 so SPI & PWM work cleanly
  gpio_reset_pin(GPIO_NUM_21);
  gpio_reset_pin(GPIO_NUM_20);
  gpio_reset_pin(GPIO_NUM_10);
  gpio_reset_pin(GPIO_NUM_3);
  gpio_reset_pin(GPIO_NUM_1);
  gpio_reset_pin(GPIO_NUM_0);

  tft.init();
  applyDisplaySettings();

  canvas.setColorDepth(8);
  canvas.createSprite(SCREEN_W, SCREEN_H);

  initEnvironment();

  if (wifiEnabled) {
    enableWifi();
    setupWebServer();
  } else {
    WiFi.mode(WIFI_OFF);
    showHud("WiFi OFF (Hold 5s: ON)", 3000);
  }
}

void loop() {
  uint32_t now = millis();
  handleButton(now);
  handleVibration(now);
  handleWifi(now);
  if (wifiEnabled) {
    server.handleClient();
  }
  updateSimulation(now);
  renderFrame(now);
  delay(20);
}
