#include "graphics.h"
#include <algorithm>
#include <string> 


// assumes you have your draw environment set up how you want
void drawHexagonOutline(float xCenter, float yCenter, float radius, float depth, u32 color, float thickness){
    C2D_DrawLine(xCenter, yCenter-radius, color, xCenter + sqrtf(3)*radius/2, yCenter - (radius/2), color, thickness, depth);
    C2D_DrawLine(xCenter + sqrtf(3)*radius/2, yCenter - (radius/2), color, xCenter + sqrtf(3)*radius/2, yCenter + (radius/2), color, thickness, depth);
    C2D_DrawLine(xCenter + sqrtf(3)*radius/2, yCenter + (radius/2), color, xCenter, yCenter+radius, color, thickness, depth);
    
    C2D_DrawLine(xCenter, yCenter+radius, color, xCenter- sqrtf(3)*radius/2, yCenter+radius/2, color, thickness, depth);
    C2D_DrawLine(xCenter - sqrtf(3)*radius/2, yCenter + (radius/2), color, xCenter - sqrtf(3)*radius/2, yCenter - (radius/2), color, thickness, depth);
    C2D_DrawLine(xCenter - sqrtf(3)*radius/2, yCenter - (radius/2), color, xCenter, yCenter-radius, color, thickness, depth);
}

void drawPuzzle(GfxObj* gfx, Game* game, int x, int y, int size, u32 clr, u32 bgClr){
    int rad = game->level.radius;
    float hexRad = innerHexRadius(rad, size/2);
    // iterate through all the hexagons to draw them
    for(int q = -rad; q <= rad; q++){
        for(int r = std::max(-rad, -q-rad); r <= std::min(rad, -q+rad); r++){
            float screenX, screenY;
            HexCoord crd;
            crd.q = q; crd.r = r;
            hexCoordToScreenPos(&screenX, &screenY, crd, x, y, rad, size/2);
            drawHexagonOutline(screenX, screenY, hexRad, 0, clr, 1);
        }
    }

    float squareRad = hexRad * 0.3;
    float circRad = hexRad * 0.4;
    float textHeightIdeal = hexRad*2 * 0.7;
        
    for(auto pieceAndCoord : game->level.pieces){
        PuzzlePiece piece = pieceAndCoord.second;
        if(piece.type == X_CROSS){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, x, y, rad, size/2);
            C2D_DrawRectSolid(screenX - squareRad, screenY - squareRad, 0, squareRad * 2, squareRad * 2, clr);
        } else if(piece.type == NUMBER){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, x, y, rad, size/2);
            // this text stuff could/should prob be moved out of the loop
            static C2D_Text numText;
            C2D_TextParse(&numText, gfx->textBuffer, std::to_string(piece.data).c_str());
            C2D_TextOptimize(&numText);
            float textWidthDef, textHeightDef;
            C2D_TextGetDimensions(&numText, 1, 1, &textWidthDef, &textHeightDef);
            float textScale = textHeightIdeal / textHeightDef;
            float actualWidth = textWidthDef * textScale;
            C2D_DrawText(&numText, 0, screenX - (actualWidth/2), screenY - (textHeightIdeal/2), 0, textScale, textScale);
        }
        // do the circles later for performance?
    }

    // circles now
    for(auto pieceAndCoord : game->level.pieces){
        PuzzlePiece piece = pieceAndCoord.second;
        if(piece.type == STRAIGHT_LINE){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, x, y, rad, size/2);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad, clr);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad-2, bgClr);
        } else if(piece.type == ROTATE_LINE){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, x, y, rad, size/2);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad, clr);
        }
    }

    // ok so it sayssss we're not supposed to switch back and forth between circles and not circles. But. i want lines over my circles sooo.
    // idk, maybe rewrite to use a triangle fan based thing for the circles instead?

    // doing lines now

    static u32 clrGreen = C2D_Color32(0x43, 0x9f, 0x43, 0xA0);

    for(HexLine line : game->lines){
        float xStart, yStart, xEnd, yEnd;
        hexCoordToScreenPos(&xStart, &yStart, line.start, x, y, rad, size/2);
        hexCoordToScreenPos(&xEnd, &yEnd, line.end, x, y, rad, size/2);
        u32 clrToUse = game->victory ? clrGreen : clr;
        C2D_DrawLine(xStart, yStart, clrToUse, xEnd, yEnd, clrToUse, 3, 0);
    }
}

void drawCursor(){
    //Read the touch screen coordinates
    static u32 clrPurp = C2D_Color32(0x9f, 0x43, 0xd9, 0xA0);
    static u32 clrTransBlack = C2D_Color32(0x0, 0x0, 0x0, 0xA0);
    touchPosition touch;
    hidTouchRead(&touch);
    if(touch.px > 0 && touch.py > 0){
        C2D_DrawRectangle(touch.px-5, touch.py-5, 0, 10, 10, clrTransBlack, clrTransBlack, clrTransBlack, clrTransBlack);
    }
}

void graphicsInit(GfxObj* gfx){
    gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	// consoleInit(GFX_BOTTOM, NULL);

    
	// Create screens
	C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	C3D_RenderTarget* bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT); // side?
    gfx->topScreen = top;
    gfx->bottomScreen = bottom;
    gfx->textBuffer = C2D_TextBufNew(2048);
    gfx->spritesheet = C2D_SpriteSheetLoad("romfs:/gfx/sprites.t3x");
    if (!gfx->spritesheet) svcBreak(USERBREAK_PANIC);
}
void graphicsUninit(GfxObj* gfx){
    C2D_TextBufDelete(gfx->textBuffer);
    C2D_Fini();
	C3D_Fini();
	gfxExit();
    C2D_SpriteSheetFree(gfx->spritesheet);
}