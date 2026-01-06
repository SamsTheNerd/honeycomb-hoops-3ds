#pragma once

#include <citro2d.h>
#include <3ds.h>
#include "game.h"

#define SCREEN_HEIGHT 240
#define TOP_SCREEN_WIDTH 400
#define BOTTOM_SCREEN_WIDTH 320

struct GfxObj{
    C3D_RenderTarget* topScreen;
    C3D_RenderTarget* bottomScreen;
    C2D_TextBuf textBuffer;
    C2D_SpriteSheet spritesheet;
};

void drawPuzzle(GfxObj* gfx, Game* game, int x, int y, int size, u32 clr, u32 bgClr);

// idk just standardize it 
void drawCursor();

void graphicsInit(GfxObj* gfx);
void graphicsUninit(GfxObj* gfx);