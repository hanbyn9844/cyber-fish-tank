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
#include "weather_icons.h"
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
  uint8_t  rotation       = 4;
  bool     invert         = true;
  uint8_t  brightness     = 220;
  uint8_t  scene          = SCENE_STREAM;
  bool     airPump        = true;
  bool     showClock      = true;
  float    oxygen         = 88.0f;
  uint8_t  petCount       = 0;
  bool     idleDimEnabled = true;
  uint16_t idleMinutes    = 60;
  uint8_t  idleDimPct     = 10;
} state;

uint32_t lastActivityMs = 0;
bool     isIdleDimmed   = false;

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
  uint16_t level; // 0 = heart, >0 = floating "Lv.<n>"
};
static constexpr int MAX_SPARKLES = 12;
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

// Weather state (Default: NMC station MEcHR = 广东省佛山市南海区)
String weatherStation = "MEcHR";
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
  prefs.putBool("idEn", state.idleDimEnabled);
  prefs.putUShort("idMin", state.idleMinutes);
  prefs.putUChar("idPct", state.idleDimPct);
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
  state.idleDimEnabled = prefs.getBool("idEn", true);
  state.idleMinutes    = prefs.getUShort("idMin", 60);
  state.idleDimPct     = prefs.getUChar("idPct", 10);
  staSsid          = prefs.getString("ssid", DEFAULT_WIFI_SSID);
  staPass          = prefs.getString("pass", DEFAULT_WIFI_PASS);
  wifiEnabled      = prefs.getBool("wfen", true);
  weatherStation   = prefs.getString("wstn", "MEcHR");
  if (weatherStation.length() == 0) weatherStation = "MEcHR";

  if (state.rotation > 7) state.rotation = 4;
  if (state.brightness < 20) state.brightness = 20;
  if (state.scene >= SCENE_COUNT) state.scene = SCENE_STREAM;
  if (state.idleMinutes < 1) state.idleMinutes = 1;
  if (state.idleMinutes > 1440) state.idleMinutes = 1440;
  if (state.idleDimPct > 100) state.idleDimPct = 100;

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

uint8_t getEffectiveBrightness() {
  if (state.idleDimEnabled && isIdleDimmed) {
    uint8_t dimPwm = (uint8_t)((255U * state.idleDimPct + 50U) / 100U);
    return (dimPwm < state.brightness) ? dimPwm : state.brightness;
  }
  return state.brightness;
}

void applyDisplaySettings() {
  tft.setRotation(state.rotation);
  tft.invertDisplay(state.invert);
  tft.setBrightness(getEffectiveBrightness());
}

void registerActivity(uint32_t now) {
  lastActivityMs = now;
  if (isIdleDimmed) {
    isIdleDimmed = false;
    tft.setBrightness(getEffectiveBrightness());
  }
}

void updateIdleDim(uint32_t now) {
  if (!state.idleDimEnabled) {
    if (isIdleDimmed) {
      isIdleDimmed = false;
      tft.setBrightness(getEffectiveBrightness());
    }
    return;
  }
  if (!isIdleDimmed) {
    uint32_t timeoutMs = (uint32_t)state.idleMinutes * 60000UL;
    if (now - lastActivityMs >= timeoutMs) {
      isIdleDimmed = true;
      tft.setBrightness(getEffectiveBrightness());
    }
  }
}

void showHud(const String& msg, uint32_t durationMs = 2400) {
  hudMessage = msg;
  hudUntil = millis() + durationMs;
}

void dropFood(int count = 0) {
  if (count <= 0) count = random(3, 6); // 3~5 random pellets
  for (int i = 0; i < MAX_PELLETS && count > 0; ++i) {
    if (!pellets[i].active) {
      pellets[i].active = true;
      pellets[i].x = random(36, SCREEN_W - 36);
      pellets[i].y = random(24, 34);
      pellets[i].vy = 0.45f + (random(0, 20) / 100.0f);
      count--;
    }
  }
}

void spawnSparkle(float x, float y, uint16_t level = 0) {
  int slot = -1;
  for (int i = 0; i < MAX_SPARKLES; ++i) {
    if (!sparkles[i].active) {
      slot = i;
      break;
    }
  }
  if (slot < 0 && level > 0) {
    // Prioritize level-up text over an existing heart sparkle
    for (int i = 0; i < MAX_SPARKLES; ++i) {
      if (sparkles[i].level == 0) {
        slot = i;
        break;
      }
    }
  }
  if (slot < 0) return;
  sparkles[slot].active = true;
  sparkles[slot].x = (level > 0) ? constrain(x, 62.0f, (float)(SCREEN_W - 62)) : x;
  sparkles[slot].y = y;
  sparkles[slot].level = level;
  sparkles[slot].expireAt = millis() + (level > 0 ? 1400 : 700);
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
      sparkles[i].y -= (sparkles[i].level > 0) ? 0.50f : 0.45f;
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
            spawnSparkle(p.x, p.y - 26, p.info.level);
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
    if (p.y < 56) p.y = 56;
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

  // Sparkles (hearts & floating level-up numbers)
  for (int i = 0; i < MAX_SPARKLES; ++i) {
    if (!sparkles[i].active) continue;
    int sx = (int)sparkles[i].x;
    int sy = (int)sparkles[i].y;
    if (sparkles[i].level > 0) {
      char lvBuf[12];
      snprintf(lvBuf, sizeof(lvBuf), "Lv.%u", sparkles[i].level);
      canvas.setTextColor(0xFFE0);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextSize(2);
      // 3-pass offset for crisp bold strokes at size 2
      canvas.drawString(lvBuf, sx, sy);
      canvas.drawString(lvBuf, sx + 1, sy);
      canvas.drawString(lvBuf, sx, sy + 1);
      canvas.setTextSize(1);
    } else {
      canvas.fillCircle(sx - 2, sy, 2, 0xF81F);
      canvas.fillCircle(sx + 2, sy, 2, 0xF81F);
      canvas.fillTriangle(sx - 4, sy + 1, sx + 4, sy + 1, sx, sy + 5, 0xF81F);
    }
  }

  if (now < hudUntil) {
    canvas.fillRoundRect(22, 28, SCREEN_W - 44, 22, 6, 0x18E3);
    canvas.setTextColor(0xFFFF);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextSize(1);
    canvas.drawString(hudMessage, SCREEN_W / 2, 39);
  } else if (state.showClock) {
    // Minimalist holographic clock + Chinese weather widget inside 2.54cm prism safe area
    time_t tnow = time(nullptr);
    struct tm ti;
    localtime_r(&tnow, &ti);
    if (ti.tm_year > 116) {
      char tbuf[8];
      snprintf(tbuf, sizeof(tbuf), "%02d:%02d", ti.tm_hour, ti.tm_min);
      canvas.setTextColor(0xE7FF);
      canvas.setTextDatum(TL_DATUM);
      canvas.setTextSize(3);
      canvas.drawString(tbuf, 22, 28);
      canvas.setTextSize(1);
    }
    if (hasWeather) {
      drawWeatherWidget(canvas, SCREEN_W - 22, 28, weatherTemp, weatherCode);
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
    registerActivity(now);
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
    registerActivity(now);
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
  static bool     hasTapFed = false;

  if (!vibTriggered) return;
  vibTriggered = false;

  if (now - lastVibMs < 250) return; // 250ms debounce to prevent 1 bump -> 2 taps
  lastVibMs = now;
  registerActivity(now);

  // Light tap feeds immediately if >= 1.5s since last tap feed;
  // taps within 1.5s only startle the fish (continuous tapping feeds every 1.5s).
  if (!hasTapFed || (now - lastTapFeedMs >= 1500)) {
    hasTapFed = true;
    lastTapFeedMs = now;
    dropFood();
    for (int i = 0; i < state.petCount; ++i) {
      pets[i].scareLevel = 1;
      pets[i].scaredUntil = now + 550;
      pets[i].facingRight = (random(0, 2) == 0);
      pets[i].targetY = random(42, SCREEN_H - 48);
    }
  } else {
    for (int i = 0; i < state.petCount; ++i) {
      bool rapidTap = (now < pets[i].scaredUntil);
      pets[i].scareLevel = rapidTap ? 2 : 1;
      pets[i].scaredUntil = now + (rapidTap ? 900 : 550);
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
    server.sendHeader("Content-Encoding", "gzip");
    server.send_P(200, "text/html; charset=utf-8", (const char*)INDEX_HTML_GZ, sizeof(INDEX_HTML_GZ));
  });

  server.on("/api/state", HTTP_GET, []() {
    uint32_t idleSec = (millis() - lastActivityMs) / 1000UL;
    String j = "{";
    j += "\"rot\":" + String(state.rotation);
    j += ",\"inv\":" + String(state.invert ? "true" : "false");
    j += ",\"bri\":" + String(state.brightness);
    j += ",\"sc\":" + String(state.scene);
    j += ",\"air\":" + String(state.airPump ? "true" : "false");
    j += ",\"clk\":" + String(state.showClock ? "true" : "false");
    j += ",\"idleEn\":" + String(state.idleDimEnabled ? "true" : "false");
    j += ",\"idleMin\":" + String(state.idleMinutes);
    j += ",\"idlePct\":" + String(state.idleDimPct);
    j += ",\"dimmed\":" + String((state.idleDimEnabled && isIdleDimmed) ? "true" : "false");
    j += ",\"idleSec\":" + String(idleSec);
    j += ",\"hasW\":" + String(hasWeather ? "true" : "false");
    j += ",\"wt\":" + String(weatherTemp, 1);
    j += ",\"wc\":" + String(weatherCode);
    j += ",\"wstn\":\"" + escapeJson(weatherStation.c_str()) + "\"";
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
    registerActivity(millis());
    dropFood();
    saveState();
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/air", HTTP_GET, []() {
    registerActivity(millis());
    state.airPump = !state.airPump;
    saveState();
    showHud(state.airPump ? "Air Pump: ON" : "Air Pump: OFF");
    server.send(200, "text/plain", state.airPump ? "1" : "0");
  });

  server.on("/api/pet/add", HTTP_GET, []() {
    registerActivity(millis());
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
    registerActivity(millis());
    int idx = server.arg("i").toInt();
    if (idx >= 0 && idx < state.petCount) {
      pets[idx].happyUntil = millis() + 1200;
      pets[idx].info.exp += 5;
      if (pets[idx].info.exp >= 50) {
        pets[idx].info.exp -= 50;
        pets[idx].info.level++;
        spawnSparkle(pets[idx].x, pets[idx].y - 26, pets[idx].info.level);
      }
      spawnSparkle(pets[idx].x, pets[idx].y - 16);
      saveState();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/pet/rename", HTTP_GET, []() {
    registerActivity(millis());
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
    registerActivity(millis());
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
    registerActivity(millis());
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
    registerActivity(millis());
    uint8_t id = (uint8_t)constrain(server.arg("id").toInt(), 0, SCENE_COUNT - 1);
    state.scene = id;
    saveState();
    showHud("Scene #" + String(id + 1));
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/rot", HTTP_GET, []() {
    registerActivity(millis());
    state.rotation = (state.rotation + 1) % 8;
    applyDisplaySettings();
    saveState();
    showHud("Prism Rot: " + String(state.rotation));
    server.send(200, "text/plain", String(state.rotation));
  });

  server.on("/api/inv", HTTP_GET, []() {
    registerActivity(millis());
    state.invert = !state.invert;
    applyDisplaySettings();
    saveState();
    showHud(state.invert ? "Invert: ON" : "Invert: OFF");
    server.send(200, "text/plain", state.invert ? "1" : "0");
  });

  server.on("/api/clk", HTTP_GET, []() {
    registerActivity(millis());
    state.showClock = !state.showClock;
    saveState();
    showHud(state.showClock ? "Clock: ON" : "Clock: OFF");
    server.send(200, "text/plain", state.showClock ? "1" : "0");
  });

  server.on("/api/weather", HTTP_GET, []() {
    registerActivity(millis());
    String st = server.arg("stn");
    st.trim();
    if (st.length() > 0 && st.length() <= 12) {
      weatherStation = st;
      prefs.putString("wstn", weatherStation);
      hasWeather = false;
      weatherRetryAt = millis() + 200;
      showHud("Weather: " + weatherStation);
      server.send(200, "text/plain", "OK");
    } else {
      server.send(400, "text/plain", "Invalid Station");
    }
  });

  server.on("/api/bri", HTTP_GET, []() {
    registerActivity(millis());
    if (server.hasArg("v")) {
      state.brightness = (uint8_t)constrain(server.arg("v").toInt(), 20, 255);
      applyDisplaySettings();
      saveState();
    }
    server.send(200, "text/plain", String(state.brightness));
  });

  server.on("/api/idle", HTTP_GET, []() {
    uint32_t now = millis();
    bool changed = false;
    if (server.hasArg("en")) {
      state.idleDimEnabled = (server.arg("en").toInt() != 0);
      changed = true;
    }
    if (server.hasArg("min")) {
      state.idleMinutes = (uint16_t)constrain(server.arg("min").toInt(), 1, 1440);
      changed = true;
    }
    if (server.hasArg("pct")) {
      state.idleDimPct = (uint8_t)constrain(server.arg("pct").toInt(), 0, 100);
      changed = true;
    }
    if (server.hasArg("dim") && server.arg("dim").toInt() != 0) {
      if (state.idleDimEnabled) {
        isIdleDimmed = true;
        tft.setBrightness(getEffectiveBrightness());
      }
      server.send(200, "text/plain", "OK");
      return;
    }
    if (server.hasArg("wake") && server.arg("wake").toInt() != 0) {
      registerActivity(now);
      server.send(200, "text/plain", "OK");
      return;
    }
    registerActivity(now);
    if (changed) {
      saveState();
      applyDisplaySettings();
      if (state.idleDimEnabled) {
        showHud("Idle: " + String(state.idleMinutes) + "m -> " + String(state.idleDimPct) + "%");
      } else {
        showHud("Auto-Dim: OFF");
      }
    }
    server.send(200, "text/plain", "OK");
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
      registerActivity(millis());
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
  client.setTimeout(3000);
  if (!client.connect("www.nmc.cn", 80)) return;

  client.print(
    "GET /rest/weather?stationid=" + weatherStation + " HTTP/1.1\r\n"
    "Host: www.nmc.cn\r\n"
    "User-Agent: curl/8.0\r\n"
    "Connection: close\r\n\r\n"
  );

  uint32_t t0 = millis();
  String resp = "";
  resp.reserve(1024);
  while (millis() - t0 < 3000) {
    while (client.available()) {
      resp += (char)client.read();
      if (resp.length() > 950 && resp.indexOf("\"wind\":") >= 0) break;
    }
    if (resp.length() > 950 && resp.indexOf("\"wind\":") >= 0) break;
    if (!client.connected() && !client.available()) break;
    delay(5);
  }
  client.stop();

  int rIdx = resp.indexOf("\"real\":");
  if (rIdx < 0) return;
  String sub = resp.substring(rIdx);
  int tIdx = sub.indexOf("\"temperature\":");
  int iIdx = sub.indexOf("\"info\":\"");
  if (tIdx < 0 || iIdx < 0) return;

  weatherTemp = sub.substring(tIdx + 14).toFloat();
  int iEnd = sub.indexOf('"', iIdx + 8);
  String info = (iEnd > iIdx) ? sub.substring(iIdx + 8, iEnd) : "";

  if (info.indexOf("雷") >= 0) {
    weatherCode = 95;
  } else if (info.indexOf("雨") >= 0) {
    weatherCode = 61;
  } else if (info.indexOf("雪") >= 0) {
    weatherCode = 71;
  } else if (info.indexOf("雾") >= 0 || info.indexOf("霾") >= 0) {
    weatherCode = 45;
  } else if (info.indexOf("云") >= 0 || info.indexOf("阴") >= 0) {
    weatherCode = 2;
  } else {
    weatherCode = 0;
  }
  hasWeather = true;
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
  lastActivityMs = millis();
  isIdleDimmed = false;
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
  updateIdleDim(now);
  handleWifi(now);
  if (wifiEnabled) {
    server.handleClient();
  }
  updateSimulation(now);
  renderFrame(now);
  delay(20);
}
