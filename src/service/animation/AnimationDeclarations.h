#pragma once

#include "Animation.h"
#include "Timing.h"
#include "BlinkAnimation.h"
#include "RainbowAnimation.h"
#include "SquareAnimation.h"
#include "FireAnimation.h"

#include "LarsonScanner.h"
#include "PhysicalAnimation.h"
#include "AccelerationColorAnimation.h"
#include "StaticMapAnimation.h"
#include "PulsatingAnimation.h"

#ifndef AnimationDeclarations_h
#define AnimationDeclarations_h

DEFINE_GRADIENT_PALETTE(sunsetPalette) {
    0,     255,  94,  77,  // fiery red
    64,    255, 137, 58,  // orange
    128,   255, 214, 10,  // yellow
    192,   72,  7,  65,   // purple
    255,   41,  10,  89    // dark purple
};
CRGBPalette16 sunsetPal = sunsetPalette;


DEFINE_GRADIENT_PALETTE(forestPalette) {
    0,     5,   56,   3,   // deep green
    64,    18,  85,  9,   // medium green
    128,   140, 209, 60,  // light green
    192,   83,  123, 9,   // moss green
    255,   60,  77,  3    // dark moss green
};
CRGBPalette16 forestPal = forestPalette;

DEFINE_GRADIENT_PALETTE(beachPalette) {
    0,     198, 207, 181, // sand color
    64,    56,  128, 164, // sea blue
    128,   227, 238, 192, // light sand color
    192,   31,  58,  76,  // deep sea blue
    255,   227, 174, 88   // bright sand color
};
CRGBPalette16 beachPal = beachPalette;

DEFINE_GRADIENT_PALETTE(winterMorningPalette) {
    0,     242, 250, 255, // very light blue
    64,    140, 154, 179, // grayish-blue
    128,   91,  96,  106, // deeper blue
    192,   47,  54,  64,  // almost black-blue
    255,   13,  8,   30   // night color
};
CRGBPalette16 winterMorningPal = winterMorningPalette;

DEFINE_GRADIENT_PALETTE(autumnLeavesPalette) {
    0,     223, 85,  32,  // burnt orange
    64,    178, 34,  12,  // deep red
    128,   102, 19,  5,   // brown
    192,   255, 134, 56,  // bright orange
    255,   197, 90,  17   // pumpkin color
};
CRGBPalette16 autumnLeavesPal = autumnLeavesPalette;

DEFINE_GRADIENT_PALETTE(galaxyPalette) {
    0,     12,  12,  64,   // deep space blue
    64,    28,  0,   104,  // nebula purple
    128,   54,  3,   83,   // galaxy purple
    192,   9,   4,   28,   // dark space blue
    255,   255, 29,  187   // bright pink
};
CRGBPalette16 galaxyPal = CRGBPalette16(galaxyPalette);

DEFINE_GRADIENT_PALETTE(desertOasisPalette) {
    0,     252, 182, 3,    // golden sand
    64,    42,  87,  141,  // oasis blue
    128,   207, 110, 13,   // dune orange
    192,   58,  115, 191,  // sky blue
    255,   5,   42,  85    // nightfall blue
};
CRGBPalette16 desertOasisPal = CRGBPalette16(desertOasisPalette);


DEFINE_GRADIENT_PALETTE(cherryBlossomPalette) {
    0,     248, 187, 208,  // blossom pink
    64,    108, 49,  66,   // branch brown
    128,   255, 235, 237,  // petal white
    192,   170, 51,  85,   // deep blossom color
    255,   72,  10,  37    // night shadow
};
CRGBPalette16 cherryBlossomPal = CRGBPalette16(cherryBlossomPalette);


DEFINE_GRADIENT_PALETTE(candyLandPalette) {
    0,     255, 105, 180,  // hot pink
    64,    255, 20,  147,  // deep pink
    128,   147, 112, 219,  // medium purple
    192,   50,  205, 50,   // lime green
    255,   255, 140, 0     // dark orange
};
CRGBPalette16 candyLandPal = CRGBPalette16(candyLandPalette);

DEFINE_GRADIENT_PALETTE(neonNightsPalette) {
    0,     204, 0,   204,  // neon purple
    64,    0,   204, 204, // neon cyan
    128,   204, 0,   0,   // neon red
    192,   0,   204, 0,   // neon green
    255,   0,   0,   204  // neon blue
};
CRGBPalette16 neonNightsPal = CRGBPalette16(neonNightsPalette);

DEFINE_GRADIENT_PALETTE(festivalFeverPalette) {
    0,     255, 0,   127,  // neon pink
    64,    127, 0,   255, // electric purple
    128,   255, 223, 0,   // golden yellow
    192,   0,   255, 64,  // lime green
    255,   255, 64,  0    // bright orange
};
CRGBPalette16 festivalFeverPal = CRGBPalette16(festivalFeverPalette);

DEFINE_GRADIENT_PALETTE(popArtPalette) {
    0,     255, 0,   0,    // bright red
    64,    0,   0,   255, // bright blue
    128,   255, 255, 0,   // yellow
    192,   255, 165, 0,   // orange
    255,   255, 20,  147  // deep pink
};
CRGBPalette16 popArtPal = CRGBPalette16(popArtPalette);


DEFINE_GRADIENT_PALETTE(rainbowDelightPalette) {
    0,     255, 0,   0,    // red
    51,    255, 165, 0,   // orange
    102,   255, 255, 0,   // yellow
    153,   0,   128, 0,   // green
    204,   0,   0,   255, // blue
    255,   75,  0,   130   // indigo
};
CRGBPalette16 rainbowDelightPal = CRGBPalette16(rainbowDelightPalette);

#endif