#pragma once

#include <citro2d.h>
#include "game.h"
// #include "utils.h"

#define SCREEN_HEIGHT 240
#define TOP_SCREEN_WIDTH 400
#define BOTTOM_SCREEN_WIDTH 320

void drawGame(C3D_RenderTarget* topScreen, C3D_RenderTarget* bottomScreen, Game* game);