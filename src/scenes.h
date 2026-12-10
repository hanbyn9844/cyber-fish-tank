#pragma once

#include <LovyanGFX.hpp>
#include <math.h>
#include <stdint.h>

enum SceneId : uint8_t {
  SCENE_STREAM    = 0,
  SCENE_CORAL     = 1,
  SCENE_SHIPWRECK = 2,
  SCENE_VOLCANO   = 3,
  SCENE_ICECAVE   = 4,
  SCENE_RUINS     = 5,
  SCENE_COUNT     = 6
};

inline const char* getSceneName(uint8_t id) {
  static const char* names[SCENE_COUNT] = {
    "水草溪流", "珊瑚礁", "沉船遗迹", "海底火山", "冰晶洞穴", "失落神殿"
  };
  return (id < SCENE_COUNT) ? names[id] : "水草溪流";
}

inline void drawSeaweedCluster(LovyanGFX& canvas, int baseX, int height, uint16_t color, float phase, uint32_t now) {
  int prevX = baseX;
  int prevY = 238;
  int segs = 6;
  int segH = height / segs;
  for (int s = 1; s <= segs; ++s) {
    float sway = sinf(now * 0.0025f + phase + s * 0.55f) * (s * 1.4f);
    int nx = baseX + (int)sway;
    int ny = 238 - s * segH;
    canvas.drawLine(prevX, prevY, nx, ny, color);
    canvas.drawLine(prevX + 1, prevY, nx + 1, ny, color);
    prevX = nx;
    prevY = ny;
  }
}

inline void drawBranchCoral(LovyanGFX& canvas, int x, int y, int h, uint16_t col) {
  canvas.fillRect(x - 2, y - h, 4, h, col);
  canvas.fillRect(x - 8, y - h + 6, 6, 3, col);
  canvas.fillRect(x - 8, y - h - 4, 3, 10, col);
  canvas.fillRect(x + 2, y - h + 10, 6, 3, col);
  canvas.fillRect(x + 5, y - h + 1, 3, 10, col);
}

inline void drawSceneBackground(LovyanGFX& canvas, uint8_t sceneId, uint32_t now) {
  switch (sceneId) {
    case SCENE_STREAM: {
      static const int xs[6] = { 20, 48, 92, 145, 190, 220 };
      static const int hs[6] = { 42, 30, 38, 46, 34, 44 };
      static const uint16_t cs[6] = { 0x05E0, 0x04A0, 0x0660, 0x05E0, 0x04A0, 0x0660 };
      for (int i = 0; i < 6; ++i) {
        drawSeaweedCluster(canvas, xs[i], hs[i], cs[i], i * 0.9f, now);
      }
      canvas.drawFastHLine(8, 238, 224, 0x3186);
      canvas.fillRoundRect(58, 232, 14, 6, 2, 0x7BEF);
      canvas.fillRoundRect(166, 233, 12, 5, 2, 0x5AEB);
      break;
    }
    case SCENE_CORAL: {
      drawBranchCoral(canvas, 28, 238, 34, 0xF810);
      drawBranchCoral(canvas, 68, 238, 22, 0xFA60);
      drawBranchCoral(canvas, 175, 238, 26, 0xB81F);
      drawBranchCoral(canvas, 212, 238, 38, 0xFBB2);
      canvas.drawFastHLine(8, 238, 224, 0x9346);
      break;
    }
    case SCENE_SHIPWRECK: {
      // Sunken pixel ship hull on bottom-left
      canvas.fillTriangle(12, 238, 12, 206, 48, 238, 0x8200);
      canvas.fillRect(18, 222, 62, 16, 0x6180);
      canvas.fillRect(42, 186, 4, 38, 0x8200); // Mast
      canvas.fillRect(28, 198, 32, 3, 0x8200); // Yardarm
      canvas.fillCircle(34, 230, 3, 0xFFE0);   // Porthole
      canvas.fillCircle(50, 230, 3, 0xFFE0);
      drawSeaweedCluster(canvas, 188, 36, 0x04A0, 0.5f, now);
      drawSeaweedCluster(canvas, 214, 44, 0x05E0, 1.8f, now);
      break;
    }
    case SCENE_VOLCANO: {
      // Bottom-center underwater volcano cone with glowing lava
      canvas.fillTriangle(72, 239, 120, 198, 168, 239, 0x4208);
      canvas.fillRect(108, 198, 24, 6, 0x2104);
      // Lava crack
      canvas.drawLine(118, 202, 114, 218, 0xF800);
      canvas.drawLine(114, 218, 124, 234, 0xFD20);
      // Glowing magma embers rising from crater
      for (int i = 0; i < 4; ++i) {
        int ey = 196 - ((now / 35 + i * 11) % 36);
        int ex = 120 + (int)(sinf(now * 0.006f + i * 1.7f) * 6.0f);
        canvas.fillCircle(ex, ey, 2, (i % 2 == 0) ? 0xF800 : 0xFFE0);
      }
      break;
    }
    case SCENE_ICECAVE: {
      // Sharp cyan/white ice crystal clusters at bottom corners
      canvas.fillTriangle(8, 239, 20, 194, 34, 239, 0x07FF);
      canvas.fillTriangle(26, 239, 40, 208, 52, 239, 0x5DFF);
      canvas.fillTriangle(184, 239, 198, 206, 212, 239, 0x5DFF);
      canvas.fillTriangle(202, 239, 218, 190, 232, 239, 0x07FF);
      canvas.drawLine(20, 196, 20, 236, 0xFFFF);
      canvas.drawLine(218, 192, 218, 236, 0xFFFF);
      canvas.drawFastHLine(8, 238, 224, 0x5DFF);
      break;
    }
    case SCENE_RUINS: {
      // Ancient broken columns
      canvas.fillRect(18, 234, 28, 5, 0x9CD3);
      canvas.fillRect(24, 194, 16, 40, 0xBDF7);
      canvas.fillRect(18, 190, 28, 4, 0x9CD3);

      canvas.fillRect(194, 234, 28, 5, 0x9CD3);
      canvas.fillRect(200, 208, 16, 26, 0xBDF7);
      canvas.fillTriangle(200, 208, 216, 208, 204, 198, 0x9CD3);

      // Vine
      drawSeaweedCluster(canvas, 32, 30, 0x05E0, 0.3f, now);
      canvas.drawFastHLine(8, 238, 224, 0x5AEB);
      break;
    }
  }
}
