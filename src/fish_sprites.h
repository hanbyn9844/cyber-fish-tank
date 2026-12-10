#pragma once

#include <LovyanGFX.hpp>
#include <stdint.h>

// 16x11 pixel-art fish sprites (facing right by default)
// Legend:
// '.' = transparent
// 'O' = primary body color
// 'W' = stripe / belly highlight
// 'B' = outline / fin accent
// 'E' = eye (black/dark)
// 'Y' = eye highlight / gold accent

static constexpr int FISH_W = 16;
static constexpr int FISH_H = 11;

// Clownfish (2-frame tail animation)
static const char* CLOWNFISH_FRAMES[2][FISH_H] = {
  {
    "......BBBB......",
    "....BBOOOOBB....",
    "..BBOOWWOOOOB...",
    ".BBOOWWWOOEYOB..",
    "BBOOOOWWOOOOOOB.",
    "BBOOOOWWOOOOOOB.",
    ".BBOOWWWOOOOOB..",
    "..BBOOWWOOOOB...",
    "....BBOOOOBB....",
    "......BBBB......",
    "................"
  },
  {
    "......BBBB......",
    "....BBOOOOBB....",
    ".BBBOOWWOOOOB...",
    "BBOOOOWWOOEYOB..",
    "BBOOOOWWOOOOOOB.",
    ".BBOOOWWOOOOOOB.",
    "BBOOOOWWOOOOOB..",
    ".BBBOOWWOOOOB...",
    "....BBOOOOBB....",
    "......BBBB......",
    "................"
  }
};

// Tang / Blue Fish (2-frame tail animation)
static const char* BLUEFISH_FRAMES[2][FISH_H] = {
  {
    ".....BBBBBB.....",
    "...BBOOOOOOBB...",
    "..BOOOOOOOOOOB..",
    "BBOOOOOOOOWEYOB.",
    "BOOOOOOOOOOOOOB.",
    ".BOOOOOOOOOOOOB.",
    "BBOOOOOOOOOOOB..",
    "..BOOOOOOOOOOB..",
    "...BBOOOOOOBB...",
    ".....BBBBBB.....",
    "................"
  },
  {
    ".....BBBBBB.....",
    "...BBOOOOOOBB...",
    ".BBOOOOOOOOOOB..",
    "BOOOOOOOOOWEYOB.",
    "BBOOOOOOOOOOOOB.",
    "BOOOOOOOOOOOOOB.",
    ".BBOOOOOOOOOOB..",
    "..BOOOOOOOOOOB..",
    "...BBOOOOOOBB...",
    ".....BBBBBB.....",
    "................"
  }
};

// Goldfish (2-frame tail animation)
static const char* GOLDFISH_FRAMES[2][FISH_H] = {
  {
    "......BBBB......",
    "....BBOOOOBB....",
    ".BBBOOOOOOOOB...",
    "BYYBOOOOOOEYOB..",
    "BYYOOOOOOOOOOOB.",
    ".BYYOOOOOOOOOOB.",
    "BYYBOOOOOOOOOB..",
    ".BBBOOOOOOOOB...",
    "....BBOOOOBB....",
    "......BBBB......",
    "................"
  },
  {
    "......BBBB......",
    "....BBOOOOBB....",
    "..BBOOOOOOOOB...",
    ".BBYOOOOOOEYOB..",
    "BYYOOOOOOOOOOOB.",
    "BYYOOOOOOOOOOOB.",
    ".BBYOOOOOOOOOB..",
    "..BBOOOOOOOOB...",
    "....BBOOOOBB....",
    "......BBBB......",
    "................"
  }
};

enum FishSpecies : uint8_t {
  SPECIES_CLOWN = 0,
  SPECIES_BLUE  = 1,
  SPECIES_GOLD  = 2,
};

inline uint16_t mapFishPixel(char c, FishSpecies species) {
  switch (species) {
    case SPECIES_CLOWN:
      switch (c) {
        case 'O': return 0xFA60; // Bright orange
        case 'W': return 0xFFFF; // White stripe
        case 'B': return 0x8000; // Dark red-brown outline
        case 'E': return 0x0000; // Eye pupil
        case 'Y': return 0xFFFF; // Eye glint
      }
      break;
    case SPECIES_BLUE:
      switch (c) {
        case 'O': return 0x04BF; // Vibrant cyan-blue
        case 'W': return 0xFFE0; // Yellow accent
        case 'B': return 0x0015; // Deep navy outline
        case 'E': return 0x0000;
        case 'Y': return 0xFFFF;
      }
      break;
    case SPECIES_GOLD:
      switch (c) {
        case 'O': return 0xFD20; // Golden orange
        case 'W': return 0xFFE0; // Gold highlight
        case 'B': return 0xC200; // Amber outline
        case 'E': return 0x0000;
        case 'Y': return 0xFFE0; // Bright yellow fin
      }
      break;
  }
  return 0x0000;
}

inline void drawFishSprite(LovyanGFX& canvas, int cx, int cy, FishSpecies species,
                           uint8_t frame, bool facingRight, int scale) {
  const char** rows = nullptr;
  switch (species) {
    case SPECIES_CLOWN: rows = CLOWNFISH_FRAMES[frame & 1]; break;
    case SPECIES_BLUE:  rows = BLUEFISH_FRAMES[frame & 1];  break;
    case SPECIES_GOLD:  rows = GOLDFISH_FRAMES[frame & 1];  break;
  }
  int startX = cx - (FISH_W * scale) / 2;
  int startY = cy - (FISH_H * scale) / 2;

  for (int y = 0; y < FISH_H; ++y) {
    const char* row = rows[y];
    for (int x = 0; x < FISH_W; ++x) {
      char ch = row[facingRight ? x : (FISH_W - 1 - x)];
      if (ch == '.') continue;
      uint16_t color = mapFishPixel(ch, species);
      canvas.fillRect(startX + x * scale, startY + y * scale, scale, scale, color);
    }
  }
}
