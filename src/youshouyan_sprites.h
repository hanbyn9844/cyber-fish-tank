#pragma once

#include <LovyanGFX.hpp>
#include <stdint.h>

// 22x20 high-contrast pixel-art sprites for You Shou Yan (有兽焉)
// Designed without dark outlines so silhouettes pop cleanly on pure-black prism displays.
static constexpr int YSY_W = 22;
static constexpr int YSY_H = 20;

// 1. 天禄 (Tianlu / 皮皮): White & cyan fluffy Pixiu, gold horn, green eyes, cyan cloud tail
static const char* TIANLU_FRAMES[2][YSY_H] = {
  {
    "...........GG.........",
    "..........GGGG........",
    "......CC..WWWW..CC....",
    ".....CCCCWWWWWWCCCC...",
    "....CCWWWWWWWWWWWWCC..",
    "....CWWWEWWWWWWWEWWC..",
    "....CWWWEWWWWWWWEWWC..",
    "....CWWPWWPPPPWWPWWC..",
    ".....WWWWWWPPWWWWWW...",
    "..CC..WWWWWWWWWWWW....",
    ".CCCC.WWWWWWWWWWWW....",
    "CCCCCCWWWWWWWWWWWW....",
    "CCCC..WWWWWWWWWWWW....",
    ".CC...WWWWWWWWWWWW....",
    ".......WWWWWWWWWW.....",
    ".......WWW....WWW.....",
    ".......CC......CC.....",
    "......................",
    "......................",
    "......................"
  },
  {
    "...........GG.........",
    "..........GGGG........",
    "......CC..WWWW..CC....",
    ".....CCCCWWWWWWCCCC...",
    "....CCWWWWWWWWWWWWCC..",
    "....CWWWEWWWWWWWEWWC..",
    "....CWWWEWWWWWWWEWWC..",
    "....CWWPWWPPPPWWPWWC..",
    ".....WWWWWWPPWWWWWW...",
    ".CC...WWWWWWWWWWWW....",
    "CCCC..WWWWWWWWWWWW....",
    "CCCCC.WWWWWWWWWWWW....",
    ".CCC..WWWWWWWWWWWW....",
    "......WWWWWWWWWWWW....",
    ".......WWWWWWWWWW.....",
    ".......WWW....WWW.....",
    ".......CC......CC.....",
    "......................",
    "......................",
    "......................"
  }
};

// 2. 辟邪 (Bixie): Red & white Pixiu brother, gold horn, notched left ear, sharp eyes, red cloud tail
static const char* BIXIE_FRAMES[2][YSY_H] = {
  {
    "...........GG.........",
    "..........GGGG........",
    "......R...WWWW..RR....",
    ".....RRR.WWWWWWWRRR...",
    "....RRWWWWWWWWWWWWRR..",
    "....RWWWEWWWWWWWEWWR..",
    "....RWWWDWWWWWWWDWWR..",
    "....RWWWWWWWWWWWWWWR..",
    ".....WWWWWWWWWWWWWW...",
    "..RR..WWWWWWWWWWWW....",
    ".RRRR.WWWWWWWWWWWW....",
    "RRRRRRWWWWWWWWWWWW....",
    "RRRR..WWWWWWWWWWWW....",
    ".RR...WWWWWWWWWWWW....",
    ".......WWWWWWWWWW.....",
    ".......WWW....WWW.....",
    ".......RR......RR.....",
    "......................",
    "......................",
    "......................"
  },
  {
    "...........GG.........",
    "..........GGGG........",
    "......R...WWWW..RR....",
    ".....RRR.WWWWWWWRRR...",
    "....RRWWWWWWWWWWWWRR..",
    "....RWWWEWWWWWWWEWWR..",
    "....RWWWDWWWWWWWDWWR..",
    "....RWWWWWWWWWWWWWWR..",
    ".....WWWWWWWWWWWWWW...",
    ".RR...WWWWWWWWWWWW....",
    "RRRR..WWWWWWWWWWWW....",
    "RRRRR.WWWWWWWWWWWW....",
    ".RRR..WWWWWWWWWWWW....",
    "......WWWWWWWWWWWW....",
    ".......WWWWWWWWWW.....",
    ".......WWW....WWW.....",
    ".......RR......RR.....",
    "......................",
    "......................",
    "......................"
  }
};

// 3. 四不像 (Sibuxiang): Golden-brown deer with antlers, iconic white mask, red cloud cape
static const char* SIBUXIANG_FRAMES[2][YSY_H] = {
  {
    ".....G..........G.....",
    "....GG.G......G.GG....",
    ".....GGGM....MGGG.....",
    "......MMMMMMMMMM......",
    ".....MMWWWWWWWWMM.....",
    ".....MWWRWWWWWRWM.....",
    ".....MWWDWWWWWDWM.....",
    ".....MMWWWWWWWWMM.....",
    "......MMWWWWWWMM......",
    "....RRRRRRRRRRRRRR....",
    "...RRRRRRRRRRRRRRRR...",
    "...RRRRRRRRRRRRRRRR...",
    "....RRRRRRRRRRRRRR....",
    ".....RRRRRRRRRRRR.....",
    "......MMMM..MMMM......",
    "......MMMM..MMMM......",
    "......WWWW..WWWW......",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    ".....G..........G.....",
    "....GG.G......G.GG....",
    ".....GGGM....MGGG.....",
    "......MMMMMMMMMM......",
    ".....MMWWWWWWWWMM.....",
    ".....MWWRWWWWWRWM.....",
    ".....MWWDWWWWWDWM.....",
    ".....MMWWWWWWWWMM.....",
    "......MMWWWWWWMM......",
    "....RRRRRRRRRRRRRR....",
    "...RRRRRRRRRRRRRRRR...",
    "...RRRRRRRRRRRRRRRR...",
    "....RRRRRRRRRRRRRR....",
    ".....RRRRRRRRRRRR.....",
    "......MMMM..MMMM......",
    "......MMMM..MMMM......",
    "......WWWW..WWWW......",
    "......................",
    "......................"
  }
};

// 4. 吐宝鼠 (Tubaoshu): Plump tan mongoose spitting sparkling gold treasure orb
static const char* TUBAOSHU_FRAMES[2][YSY_H] = {
  {
    "......................",
    "......................",
    "......TT....TT........",
    ".....TTTTTTTTTT.......",
    "....TTTTTTTTTTTT......",
    "....TTTDDTTTTDDTT.....",
    "....TTTPTTTTTTPTT.GG..",
    ".....TTTTTTTTTTT.GGGG.",
    "....TTTTWWWWWWTT..GG..",
    "...TTTTWWWWWWWWTT.....",
    "..TTTTTWWWWWWWWTT.....",
    "..TT.TTWWWWWWWWTT.....",
    ".....TTTTTTTTTTTT.....",
    "......TTTTTTTTTT......",
    ".......TT....TT.......",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......................",
    "......TT....TT........",
    ".....TTTTTTTTTT.......",
    "....TTTTTTTTTTTT......",
    "....TTTDDTTTTDDTT.....",
    "....TTTPTTTTTTPTT..GG.",
    ".....TTTTTTTTTTT..GGGG",
    "....TTTTWWWWWWTT...GG.",
    "...TTTTWWWWWWWWTT.....",
    "..TTTTTWWWWWWWWTT.....",
    "..TT.TTWWWWWWWWTT.....",
    ".....TTTTTTTTTTTT.....",
    "......TTTTTTTTTT......",
    ".......TT....TT.......",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 5. 兔爷 (Tuye / Tony): White rabbit with tall ears, purple eyes & iconic purple scarf
static const char* TUYE_FRAMES[2][YSY_H] = {
  {
    ".....WW........WW.....",
    ".....WPW......WPW.....",
    ".....WPW......WPW.....",
    ".....WPW......WPW.....",
    ".....WWWWWWWWWWWW.....",
    "....WWWWWWWWWWWWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWPWWWWWWWWPWW....",
    ".....WWWWWWWWWWWW.....",
    "....UUUUUUUUUUUUUU....",
    "....UUUUUUUUUUUUUU....",
    ".....UUUU..UUUUUU.....",
    ".....WWWW..WWWWWW.....",
    ".....WWWWWWWWWWWW.....",
    "......WWWWWWWWWW......",
    "......WWW....WWW......",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    ".....WW........WW.....",
    ".....WPW......WPW.....",
    ".....WPW......WPW.....",
    ".....WPW......WPW.....",
    ".....WWWWWWWWWWWW.....",
    "....WWWWWWWWWWWWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWPWWWWWWWWPWW....",
    ".....WWWWWWWWWWWW.....",
    "....UUUUUUUUUUUUUU....",
    "....UUUUUUUUUUUUUU....",
    ".....UUUU..UUUUUU.....",
    ".....WWWW..WWWWWW.....",
    ".....WWWWWWWWWWWW.....",
    "......WWWWWWWWWW......",
    "......WWW....WWW......",
    "......................",
    "......................"
  }
};

enum YsyCharacter : uint8_t {
  YSY_TIANLU    = 0,
  YSY_BIXIE     = 1,
  YSY_SIBUXIANG = 2,
  YSY_TUBAOSHU  = 3,
  YSY_TUYE      = 4,
};

inline uint16_t mapYsyPixel(char c) {
  switch (c) {
    case 'W': return 0xFFFF; // Pure white
    case 'G': return 0xFFE0; // Bright gold
    case 'C': return 0x07FF; // Bright cyan (Tianlu)
    case 'R': return 0xF800; // Bright red (Bixie / Sibuxiang cape)
    case 'M': return 0xEC00; // Golden-brown (Sibuxiang)
    case 'T': return 0xED2A; // Warm tan (Tubaoshu)
    case 'U': return 0xB81F; // Vibrant purple (Tuye scarf & eyes)
    case 'E': return 0x07E0; // Bright green eyes
    case 'P': return 0xFBB2; // Pink blush / inner ear
    case 'D': return 0x2104; // Dark pupil / mask slit
  }
  return 0x0000;
}

inline void drawYsySprite(LovyanGFX& canvas, int cx, int cy, YsyCharacter ch,
                          uint8_t frame, bool facingRight, int scale) {
  const char** rows = nullptr;
  switch (ch) {
    case YSY_TIANLU:    rows = TIANLU_FRAMES[frame & 1];    break;
    case YSY_BIXIE:     rows = BIXIE_FRAMES[frame & 1];     break;
    case YSY_SIBUXIANG: rows = SIBUXIANG_FRAMES[frame & 1]; break;
    case YSY_TUBAOSHU:  rows = TUBAOSHU_FRAMES[frame & 1];  break;
    case YSY_TUYE:      rows = TUYE_FRAMES[frame & 1];      break;
  }
  int startX = cx - (YSY_W * scale) / 2;
  int startY = cy - (YSY_H * scale) / 2;

  for (int y = 0; y < YSY_H; ++y) {
    const char* row = rows[y];
    for (int x = 0; x < YSY_W; ++x) {
      char px = row[facingRight ? x : (YSY_W - 1 - x)];
      if (px == '.') continue;
      canvas.fillRect(startX + x * scale, startY + y * scale, scale, scale, mapYsyPixel(px));
    }
  }
}
