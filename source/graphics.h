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
};

void drawGame(GfxObj* gfx, Game* game);

void graphicsInit(GfxObj* gfx);
void graphicsUninit(GfxObj* gfx);