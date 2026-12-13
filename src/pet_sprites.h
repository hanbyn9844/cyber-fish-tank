#pragma once

#include <LovyanGFX.hpp>
#include <stdint.h>

// Unified 22x20 pixel-art templates for 11 species (6 aquatic + 5 YouShouYan)
// Template tokens:
// '.' = transparent
// 'P' = primary color (replaced by selected color palette!)
// 'S' = secondary/fin/accent color (replaced by selected color palette!)
// 'W' = white / highlight
// 'E' = eye / dark detail
// 'G' = gold accent (horns, antlers, treasure)
// 'K' = pink blush / inner ear
// 'R' = crimson red (cape / Bixie)
// 'C' = cyan (Tianlu)
// 'U' = purple (Tuye scarf)
// 'M' = brown (Sibuxiang)
// 'T' = tan (Tubaoshu)
// 'Z' = bright green (eyes)

static constexpr int PET_W = 22;
static constexpr int PET_H = 20;

enum PetSpecies : uint8_t {
  SP_GOLDFISH  = 0,
  SP_BETTA     = 1,
  SP_CLOWN     = 2,
  SP_JELLYFISH = 3,
  SP_TURTLE    = 4,
  SP_OCTOPUS   = 5,
  SP_TIANLU    = 6,
  SP_BIXIE     = 7,
  SP_SIBUXIANG = 8,
  SP_TUBAOSHU  = 9,
  SP_TUYE      = 10,
  SP_CAICAI    = 11,
  SP_COUNT     = 12
};

enum PetColor : uint8_t {
  COL_NATURAL = 0,
  COL_GOLD    = 1,
  COL_ROSE    = 2,
  COL_BLUE    = 3,
  COL_MINT    = 4,
  COL_PURPLE  = 5,
  COL_CORAL   = 6,
  COL_LEMON   = 7,
  COL_WHITE   = 8,
  COL_EMERALD = 9,
  COL_COUNT   = 10
};

inline const char* getSpeciesName(uint8_t sp) {
  static const char* names[SP_COUNT] = {
    "金鱼", "斗鱼", "小丑鱼", "水母", "海龟", "章鱼",
    "天禄", "辟邪", "四不像", "吐宝鼠", "兔爷", "财财"
  };
  return (sp < SP_COUNT) ? names[sp] : "未知";
}

inline const char* getColorName(uint8_t c) {
  static const char* names[COL_COUNT] = {
    "自然色", "金橙", "玫红", "海蓝", "薄荷绿",
    "淡紫", "珊瑚橙", "柠檬黄", "冰白", "墨绿"
  };
  return (c < COL_COUNT) ? names[c] : "自然色";
}

// 0. 金鱼 (Goldfish)
static const char* TPL_GOLDFISH[2][PET_H] = {
  {
    "......................",
    "......................",
    ".........SSSS.........",
    "........SSPPSS........",
    "......PPPPPPPPPP......",
    "...SSPPPPPPPPPPPP.....",
    "..SSSPPPPPPPPPPEWP....",
    ".SSSSPPPPPPPPPPPEPP...",
    ".SSSSPPPPWPPPPPPPPP...",
    "..SSSPPPPPPPPPPPPP....",
    "...SSPPPPPPPPPPPP.....",
    "......PPPPPPPPPP......",
    "........SSPPSS........",
    ".........SSSS.........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......................",
    ".........SSSS.........",
    "........SSPPSS........",
    "......PPPPPPPPPP......",
    "..SS.PPPPPPPPPPPP.....",
    ".SSSPPPPPPPPPPPPEWP...",
    "SSSSSPPPPPPPPPPPPEPP..",
    ".SSSPPPPPWPPPPPPPPP...",
    "..SS.PPPPPPPPPPPP.....",
    ".....PPPPPPPPPPPP.....",
    "......PPPPPPPPPP......",
    "........SSPPSS........",
    ".........SSSS.........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 1. 斗鱼 (Betta) - flowy tail & fins
static const char* TPL_BETTA[2][PET_H] = {
  {
    "......................",
    ".......SSSSSS.........",
    ".....SSSSSSSSSS.......",
    "..SS.PPPPPPPPPP.......",
    ".SSSSPPPPPPPPPPPP.....",
    "SSSSSPPPPPPPPPPEWP....",
    "SSSSSPPPPPPPPPPEPPP...",
    "SSSSSPPPPPPPPPPPPPP...",
    ".SSSSPPPPPPPPPPPP.....",
    "..SS.PPPPPPPPPP.......",
    ".....SSSSSSSSSS.......",
    "......SSSSSSSS........",
    ".......SSSSSS.........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    ".......SSSSSS.........",
    "....SSSSSSSSSS........",
    ".SS..PPPPPPPPPP.......",
    "SSSSSPPPPPPPPPPPP.....",
    "SSSSSPPPPPPPPPPEWP....",
    ".SSSSPPPPPPPPPPPEPP...",
    "SSSSSPPPPPPPPPPPPPP...",
    "SSSSSPPPPPPPPPPPP.....",
    ".SS..PPPPPPPPPP.......",
    "....SSSSSSSSSS........",
    ".....SSSSSSSS.........",
    "......SSSSSS..........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 2. 小丑鱼 (Clownfish)
static const char* TPL_CLOWN[2][PET_H] = {
  {
    "......................",
    "......................",
    "........SSSS..........",
    "......PPPWWPPPP.......",
    "....PPPPWWWWWPPPP.....",
    "..SSPPPPWWWWWPPEWP....",
    ".SSSPPPPWWWWWPPPEPP...",
    ".SSSPPPPWWWWWPPPPPP...",
    "..SSPPPPWWWWWPPPP.....",
    "....PPPPWWWWWPPPP.....",
    "......PPPWWPPPP.......",
    "........SSSS..........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......................",
    "........SSSS..........",
    "......PPPWWPPPP.......",
    "....PPPPWWWWWPPPP.....",
    ".SS.PPPPWWWWWPPEWP....",
    "SSSSPPPPWWWWWPPPEPP...",
    ".SS.PPPPWWWWWPPPPPP...",
    "....PPPPWWWWWPPPP.....",
    "....PPPPWWWWWPPPP.....",
    "......PPPWWPPPP.......",
    "........SSSS..........",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 3. 水母 (Jellyfish)
static const char* TPL_JELLYFISH[2][PET_H] = {
  {
    ".......PPPPPP.........",
    ".....PPPPPPPPPP.......",
    "....PPPWWPPPPPPP......",
    "...PPPPWWPPPPPPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "...SSSSSSSSSSSSSS.....",
    "....SS..SS..SS..SS....",
    "....S...SS...S...S....",
    "...S....S....S....S...",
    "...S...S......S...S...",
    "....S..S......S..S....",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......PPPPPPPP........",
    "....PPPPWWPPPPPP......",
    "...PPPPPWWPPPPPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "...SSSSSSSSSSSSSS.....",
    ".....SS..SS..SS.SS....",
    ".....S...SS...S..S....",
    "....S....S....S...S...",
    "....S...S......S..S...",
    ".....S..S......S......",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 4. 海龟 (Turtle)
static const char* TPL_TURTLE[2][PET_H] = {
  {
    "......................",
    "......................",
    "......PPPPPPPP........",
    "....PPPPSSPPPPPP......",
    "...PPPPSSSSPPPPPP.....",
    "..PPPPSSPPSSPPPPPP....",
    "..PPPPPPPPPPPPPPPEWP..",
    "..SSSSSSSSSSSSSSSSPP..",
    "...SS..SSSSSS..SS.....",
    "..SS....SSSS....SS....",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......................",
    "......PPPPPPPP........",
    "....PPPPSSPPPPPP......",
    "...PPPPSSSSPPPPPP.....",
    "..PPPPSSPPSSPPPPPP....",
    "..PPPPPPPPPPPPPPPEWP..",
    "..SSSSSSSSSSSSSSSSPP..",
    "....SS.SSSSSS.SS......",
    ".....SS.SSSS.SS.......",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 5. 章鱼 (Octopus)
static const char* TPL_OCTOPUS[2][PET_H] = {
  {
    "......PPPPPPPP........",
    "....PPPPPPPPPPPP......",
    "...PPPPWWPPPPPPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "...PPPPEWPPPEWPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "....PPPPPPPPPPPP......",
    "..SS..SS..SS..SS..SS..",
    ".SS...SS..SS..SS...SS.",
    ".S....S....S...S....S.",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  },
  {
    "......................",
    "......PPPPPPPP........",
    "....PPPPPPPPPPPP......",
    "...PPPPWWPPPPPPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "...PPPPEWPPPEWPPP.....",
    "...PPPPPPPPPPPPPP.....",
    "....PPPPPPPPPPPP......",
    "...SS..SS..SS..SS.SS..",
    "..SS...SS..SS..SS..SS.",
    "..S....S....S...S.....",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................",
    "......................"
  }
};

// 6..10 You Shou Yan (有兽焉)
static const char* TPL_TIANLU[2][PET_H] = {
  {
    "...........GG.........",
    "..........GGGG........",
    "......CC..WWWW..CC....",
    ".....CCCCWWWWWWCCCC...",
    "....CCWWWWWWWWWWWWCC..",
    "....CWWWZWWWWWWWZWWC..",
    "....CWWWZWWWWWWWZWWC..",
    "....CWWKWWKKKKWWKWWC..",
    ".....WWWWWWKKWWWWWW...",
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
    "....CWWWZWWWWWWWZWWC..",
    "....CWWWZWWWWWWWZWWC..",
    "....CWWKWWKKKKWWKWWC..",
    ".....WWWWWWKKWWWWWW...",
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

static const char* TPL_BIXIE[2][PET_H] = {
  {
    "...........GG.........",
    "..........GGGG........",
    "......R...WWWW..RR....",
    ".....RRR.WWWWWWWRRR...",
    "....RRWWWWWWWWWWWWRR..",
    "....RWWWZWWWWWWWZWWR..",
    "....RWWWEWWWWWWWEWWR..",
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
    "....RWWWZWWWWWWWZWWR..",
    "....RWWWEWWWWWWWEWWR..",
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

static const char* TPL_SIBUXIANG[2][PET_H] = {
  {
    ".....G..........G.....",
    "....GG.G......G.GG....",
    ".....GGGM....MGGG.....",
    "......MMMMMMMMMM......",
    ".....MMWWWWWWWWMM.....",
    ".....MWWRWWWWWRWM.....",
    ".....MWWEWWWWWEWM.....",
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
    ".....MWWEWWWWWEWM.....",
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

static const char* TPL_TUBAOSHU[2][PET_H] = {
  {
    "......................",
    "......................",
    "......TT....TT........",
    ".....TTTTTTTTTT.......",
    "....TTTTTTTTTTTT......",
    "....TTTEETTTTEETT.....",
    "....TTTKTTTTTTKTT.GG..",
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
    "....TTTEETTTTEETT.....",
    "....TTTKTTTTTTKTT..GG.",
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

static const char* TPL_TUYE[2][PET_H] = {
  {
    ".....WW........WW.....",
    ".....WKW......WKW.....",
    ".....WKW......WKW.....",
    ".....WKW......WKW.....",
    ".....WWWWWWWWWWWW.....",
    "....WWWWWWWWWWWWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWKWWWWWWWWKWW....",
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
    ".....WKW......WKW.....",
    ".....WKW......WKW.....",
    ".....WKW......WKW.....",
    ".....WWWWWWWWWWWW.....",
    "....WWWWWWWWWWWWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWWUUWWWWUUWWW....",
    "....WWKWWWWWWWWKWW....",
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

// 11. 财财 (Daughter's OC): Gold crown, pale-yellow ears & tail, brick-red head/arms, golden star marks & eyes, white fluffy belly
static const char* TPL_CAICAI[2][PET_H] = {
  {
    ".........GGGG.........",
    ".........GEEG.........",
    "....YYYY.GGGG.YYYY....",
    "....YYYYRRRRRRYYKY....",
    "....YYRRRGRRGRRRYY....",
    ".....RRRRRRRRRRRR.....",
    ".....RRRRGGRRGGRR.....",
    ".....RRRRWWGGRRRR.....",
    "..RRR..WWWWWWWW.......",
    "..RGRRWWWWWWWWWRRR....",
    "..RRRRWWYWWWWWRRRR....",
    "...RRRWWWWWWWWWRR.....",
    "......WWWWWWWWWW......",
    "...YY.WWWWWWWWWW......",
    "..YYYYWWWWWWWWWW......",
    ".YYYYYWWWWWWWWWW......",
    "..YYY..WWWWWWWW.......",
    ".......WWW..WWW.......",
    ".......GGG..GGG.......",
    "......................"
  },
  {
    "......................",
    ".........GGGG.........",
    ".........GEEG.........",
    "....YYYY.GGGG.YYYY....",
    "....YYYYRRRRRRYYKY....",
    "....YYRRRGRRGRRRYY....",
    ".....RRRRRRRRRRRR.....",
    ".....RRRRGGRRGGRR.....",
    ".....RRRRWWGGRRRR.....",
    "..RRR..WWWWWWWW.......",
    "..RGRRWWWWWWWWWRRR....",
    "..RRRRWWYWWWWWRRRR....",
    "...RRRWWWWWWWWWRR.....",
    "......WWWWWWWWWW......",
    "..YYY.WWWWWWWWWW......",
    ".YYYYYWWWWWWWWWW......",
    "..YYY..WWWWWWWW.......",
    ".......WWW..WWW.......",
    ".......GGG..GGG.......",
    "......................"
  }
};

inline void getColorPair(uint8_t sp, uint8_t colIdx, uint16_t& primary, uint16_t& secondary) {
  if (colIdx == COL_NATURAL) {
    switch (sp) {
      case SP_GOLDFISH:  primary = 0xFD20; secondary = 0xFA60; return;
      case SP_BETTA:     primary = 0x05FF; secondary = 0xF81F; return;
      case SP_CLOWN:     primary = 0xFA60; secondary = 0xC200; return;
      case SP_JELLYFISH: primary = 0xFBBF; secondary = 0xB81F; return;
      case SP_TURTLE:    primary = 0x2E85; secondary = 0x9E04; return;
      case SP_OCTOPUS:   primary = 0xF986; secondary = 0xC800; return;
      default:           primary = 0xFFFF; secondary = 0x07FF; return;
    }
  }
  switch (colIdx) {
    case COL_GOLD:    primary = 0xFD20; secondary = 0xFFE0; break;
    case COL_ROSE:    primary = 0xF810; secondary = 0xFBBF; break;
    case COL_BLUE:    primary = 0x04BF; secondary = 0x5DFF; break;
    case COL_MINT:    primary = 0x4FE8; secondary = 0x05E0; break;
    case COL_PURPLE:  primary = 0xB81F; secondary = 0xE5DF; break;
    case COL_CORAL:   primary = 0xFA60; secondary = 0xF800; break;
    case COL_LEMON:   primary = 0xFFE0; secondary = 0xFE60; break;
    case COL_WHITE:   primary = 0xFFFF; secondary = 0xBDF7; break;
    case COL_EMERALD: primary = 0x05E0; secondary = 0x03E0; break;
    default:          primary = 0xFD20; secondary = 0xFFE0; break;
  }
}

inline uint16_t mapPetPixel(char c, uint8_t sp, uint8_t colIdx, uint16_t pri, uint16_t sec) {
  switch (c) {
    case 'P': return pri;
    case 'S': return sec;
    case 'W': return 0xFFFF;
    case 'E': return 0x2104;
    case 'G': return 0xFFE0;
    case 'K': return 0xFBB2;
    case 'Z': return 0x07E0;
    case 'R': return (colIdx == COL_NATURAL) ? 0xF800 : pri;
    case 'C': return (colIdx == COL_NATURAL) ? 0x07FF : pri;
    case 'U': return (colIdx == COL_NATURAL) ? 0xB81F : pri;
    case 'M': return (colIdx == COL_NATURAL) ? 0xEC00 : pri;
    case 'T': return (colIdx == COL_NATURAL) ? 0xED2A : pri;
    case 'Y': return (colIdx == COL_NATURAL) ? 0xFF6E : pri; // Pale yellow (Caicai ears/tail)
  }
  return 0x0000;
}

inline void drawPetSprite(LovyanGFX& canvas, int cx, int cy, uint8_t sp, uint8_t colIdx,
                          uint8_t frame, bool facingRight, int scale = 2) {
  const char** rows = nullptr;
  uint8_t f = frame & 1;
  switch (sp) {
    case SP_GOLDFISH:  rows = TPL_GOLDFISH[f];  break;
    case SP_BETTA:     rows = TPL_BETTA[f];     break;
    case SP_CLOWN:     rows = TPL_CLOWN[f];     break;
    case SP_JELLYFISH: rows = TPL_JELLYFISH[f]; break;
    case SP_TURTLE:    rows = TPL_TURTLE[f];    break;
    case SP_OCTOPUS:   rows = TPL_OCTOPUS[f];   break;
    case SP_TIANLU:    rows = TPL_TIANLU[f];    break;
    case SP_BIXIE:     rows = TPL_BIXIE[f];     break;
    case SP_SIBUXIANG: rows = TPL_SIBUXIANG[f]; break;
    case SP_TUBAOSHU:  rows = TPL_TUBAOSHU[f];  break;
    case SP_TUYE:      rows = TPL_TUYE[f];      break;
    case SP_CAICAI:    rows = TPL_CAICAI[f];    break;
    default:           rows = TPL_GOLDFISH[f];  break;
  }

  uint16_t pri = 0xFD20, sec = 0xFA60;
  getColorPair(sp, colIdx, pri, sec);

  int startX = cx - (PET_W * scale) / 2;
  int startY = cy - (PET_H * scale) / 2;

  for (int y = 0; y < PET_H; ++y) {
    const char* row = rows[y];
    for (int x = 0; x < PET_W; ++x) {
      char px = row[facingRight ? x : (PET_W - 1 - x)];
      if (px == '.') continue;
      canvas.fillRect(startX + x * scale, startY + y * scale, scale, scale,
                      mapPetPixel(px, sp, colIdx, pri, sec));
    }
  }
}
