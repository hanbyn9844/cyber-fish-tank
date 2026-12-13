#pragma once

#include <LovyanGFX.hpp>
#include <stdint.h>

// 12x12 crisp bitmap Chinese glyphs for weather status (uses <400 bytes Flash)
enum CnGlyphId : uint8_t {
  CN_QING = 0, // 晴
  CN_DUO  = 1, // 多
  CN_YUN  = 2, // 云
  CN_WU   = 3, // 雾
  CN_YU   = 4, // 雨
  CN_XUE  = 5, // 雪
  CN_LEI  = 6, // 雷
};

static const char* CN_GLYPHS[7][12] = {
  // 晴
  {
    ".....######.",
    ".###.#....#.",
    ".#.#.######.",
    ".###.#....#.",
    ".#.#.######.",
    ".#.#........",
    ".###.######.",
    ".....#....#.",
    ".....######.",
    ".....#....#.",
    ".....#...##.",
    "............"
  },
  // 多
  {
    ".....##.....",
    "....#..###..",
    "...#.....#..",
    "..###...#...",
    "....#..#....",
    "..##.##.....",
    ".....#......",
    "....#..###..",
    "...#.....#..",
    "..###...#...",
    "....#..#....",
    "..##..#....."
  },
  // 云
  {
    "............",
    "..########..",
    "............",
    "............",
    ".##########.",
    ".....#......",
    "....#.......",
    "...#.....#..",
    "..#.......#.",
    ".##########.",
    "..........#.",
    "............"
  },
  // 雾
  {
    ".##########.",
    ".....#......",
    "###########.",
    "#....#....#.",
    ".###.#.###..",
    ".....#......",
    "....##.###..",
    "...#.#...#..",
    "..#...###...",
    ".####.#..##.",
    ".....#......",
    "...##......."
  },
  // 雨
  {
    ".##########.",
    ".....#......",
    "###########.",
    "#....#....#.",
    "#.##.#.##.#.",
    "#....#....#.",
    "#.##.#.##.#.",
    "#....#....#.",
    "#.##.#.##.#.",
    "#....#....#.",
    "#....#...##.",
    "............"
  },
  // 雪
  {
    ".##########.",
    ".....#......",
    "###########.",
    "#....#....#.",
    ".###.#.###..",
    ".....#......",
    "..########..",
    ".........#..",
    "..#######...",
    ".........#..",
    "..########..",
    "............"
  },
  // 雷
  {
    ".##########.",
    ".....#......",
    "###########.",
    "#....#....#.",
    ".###.#.###..",
    ".....#......",
    "..########..",
    "..#..#...#..",
    "..########..",
    "..#..#...#..",
    "..########..",
    "............"
  }
};

inline void drawCnGlyph(LovyanGFX& canvas, int x, int y, CnGlyphId id, uint16_t color, int scale = 2) {
  const char** rows = CN_GLYPHS[id];
  for (int r = 0; r < 12; ++r) {
    for (int c = 0; c < 12; ++c) {
      if (rows[r][c] == '#') {
        if (scale <= 1) {
          canvas.drawPixel(x + c, y + r, color);
        } else {
          canvas.fillRect(x + c * scale, y + r * scale, scale, scale, color);
        }
      }
    }
  }
}

// Draw 16x16 weather icon centered at (cx, cy)
inline void drawWeatherIcon16(LovyanGFX& canvas, int cx, int cy, int code) {
  if (code == 0) {
    // Sun (16x16)
    canvas.fillCircle(cx, cy, 5, 0xFFE0);
    canvas.drawLine(cx, cy - 8, cx, cy - 6, 0xFD20);
    canvas.drawLine(cx, cy + 6, cx, cy + 8, 0xFD20);
    canvas.drawLine(cx - 8, cy, cx - 6, cy, 0xFD20);
    canvas.drawLine(cx + 6, cy, cx + 8, cy, 0xFD20);
    canvas.drawLine(cx - 6, cy - 6, cx - 4, cy - 4, 0xFFE0);
    canvas.drawLine(cx + 4, cy + 4, cx + 6, cy + 6, 0xFFE0);
    canvas.drawLine(cx + 6, cy - 6, cx + 4, cy - 4, 0xFFE0);
    canvas.drawLine(cx - 6, cy + 6, cx - 4, cy + 4, 0xFFE0);
  } else if (code >= 1 && code <= 3) {
    // Cloud (16x16)
    canvas.fillCircle(cx - 3, cy + 2, 4, 0xBDF7);
    canvas.fillCircle(cx + 4, cy + 2, 4, 0xBDF7);
    canvas.fillCircle(cx, cy - 1, 5, 0xFFFF);
    canvas.fillRect(cx - 4, cy + 2, 9, 4, 0xFFFF);
  } else if (code == 45 || code == 48) {
    // Fog
    canvas.drawFastHLine(cx - 7, cy - 4, 14, 0xBDF7);
    canvas.drawFastHLine(cx - 5, cy - 1, 12, 0xFFFF);
    canvas.drawFastHLine(cx - 7, cy + 2, 13, 0xBDF7);
    canvas.drawFastHLine(cx - 4, cy + 5, 10, 0x9CD3);
  } else if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) {
    // Rain
    canvas.fillCircle(cx - 3, cy - 2, 4, 0x9CD3);
    canvas.fillCircle(cx + 3, cy - 2, 4, 0x9CD3);
    canvas.fillCircle(cx, cy - 4, 4, 0xBDF7);
    canvas.drawLine(cx - 4, cy + 3, cx - 5, cy + 7, 0x07FF);
    canvas.drawLine(cx,     cy + 3, cx - 1, cy + 7, 0x07FF);
    canvas.drawLine(cx + 4, cy + 3, cx + 3, cy + 7, 0x07FF);
  } else if (code >= 71 && code <= 86) {
    // Snow
    canvas.drawLine(cx, cy - 6, cx, cy + 6, 0xFFFF);
    canvas.drawLine(cx - 6, cy, cx + 6, cy, 0xFFFF);
    canvas.drawLine(cx - 4, cy - 4, cx + 4, cy + 4, 0x5DFF);
    canvas.drawLine(cx + 4, cy - 4, cx - 4, cy + 4, 0x5DFF);
  } else {
    // Storm
    canvas.fillCircle(cx - 3, cy - 3, 4, 0x7BEF);
    canvas.fillCircle(cx + 3, cy - 3, 4, 0x7BEF);
    canvas.fillCircle(cx, cy - 5, 4, 0xBDF7);
    canvas.drawLine(cx + 1, cy, cx - 2, cy + 4, 0xFFE0);
    canvas.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, 0xFFE0);
    canvas.drawLine(cx + 2, cy + 4, cx - 1, cy + 8, 0xFFE0);
  }
}

inline void drawWeatherWidget(LovyanGFX& canvas, int rightX, int topY, float temp, int code) {
  // Large layout inside 2.54cm prism safe area: [16x16 Icon] [Temp size=2] [Chinese 2x]
  char tbuf[8];
  snprintf(tbuf, sizeof(tbuf), "%dC", (int)roundf(temp));

  bool twoChars = (code >= 1 && code <= 3); // 多云
  int cnScale = twoChars ? 1 : 2;
  int cnCharW = 12 * cnScale;
  int textW = twoChars ? (cnCharW * 2 + 2) : cnCharW;
  int tempW = strlen(tbuf) * 12 + 4;
  int iconX = rightX - textW - tempW - 11;

  drawWeatherIcon16(canvas, iconX, topY + 11, code);

  canvas.setTextColor(0xFFE0);
  canvas.setTextDatum(TL_DATUM);
  canvas.setTextSize(2);
  canvas.drawString(tbuf, iconX + 11, topY + 4);
  canvas.setTextSize(1);

  int cnX = rightX - textW;
  int cnY = twoChars ? (topY + 5) : topY;
  if (code == 0) {
    drawCnGlyph(canvas, cnX, cnY, CN_QING, 0xFFE0, cnScale);
  } else if (code >= 1 && code <= 3) {
    drawCnGlyph(canvas, cnX, cnY, CN_DUO, 0xFFFF, cnScale);
    drawCnGlyph(canvas, cnX + cnCharW + 2, cnY, CN_YUN, 0xFFFF, cnScale);
  } else if (code == 45 || code == 48) {
    drawCnGlyph(canvas, cnX, cnY, CN_WU, 0xBDF7, cnScale);
  } else if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) {
    drawCnGlyph(canvas, cnX, cnY, CN_YU, 0x5DFF, cnScale);
  } else if (code >= 71 && code <= 86) {
    drawCnGlyph(canvas, cnX, cnY, CN_XUE, 0xFFFF, cnScale);
  } else {
    drawCnGlyph(canvas, cnX, cnY, CN_LEI, 0xFFE0, cnScale);
  }
}
