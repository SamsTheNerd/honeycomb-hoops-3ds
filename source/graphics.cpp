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

void drawGame(GfxObj* gfx, Game* game){
    C3D_RenderTarget* topScreen = gfx->topScreen;
    C3D_RenderTarget* bottomScreen = gfx->bottomScreen;
    u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
    u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    u32 clrPink = C2D_Color32(0x9f, 0x43, 0xd9, 0xA0);
    u32 clrGreen = C2D_Color32(0x43, 0x9f, 0x43, 0xA0);
    C2D_TextBufClear(gfx->textBuffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, clrWhite);
    C2D_SceneBegin(topScreen);

    static C2D_Text textObj;
    C2D_TextParse(&textObj, gfx->textBuffer, game->level.chats.c_str());
    C2D_DrawText(&textObj, 0, 20, 20, 0, 1, 1);

    C2D_TargetClear(bottomScreen, clrWhite);
    C2D_SceneBegin(bottomScreen);

    int rad = game->level.radius;
    float hexRad = innerHexRadius(rad, SCREEN_HEIGHT/2);
    // iterate through all the hexagons to draw them
    for(int q = -rad; q <= rad; q++){
        for(int r = std::max(-rad, -q-rad); r <= std::min(rad, -q+rad); r++){
            float screenX, screenY;
            HexCoord crd;
            crd.q = q; crd.r = r;
            hexCoordToScreenPos(&screenX, &screenY, crd, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            drawHexagonOutline(screenX, screenY, hexRad, 0, clrBlack, 1);
        }
    }

    float squareRad = hexRad * 0.3;
    float circRad = hexRad * 0.4;
    float textHeightIdeal = hexRad*2 * 0.7;
        
    for(auto pieceAndCoord : game->level.pieces){
        PuzzlePiece piece = pieceAndCoord.second;
        if(piece.type == X_CROSS){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            C2D_DrawRectSolid(screenX - squareRad, screenY - squareRad, 0, squareRad * 2, squareRad * 2, clrBlack);
        } else if(piece.type == NUMBER){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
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
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad, clrBlack);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad-2, clrWhite);
        } else if(piece.type == ROTATE_LINE){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            C2D_DrawCircleSolid(screenX, screenY, 0, circRad, clrBlack);
        }
    }

    // ok so it sayssss we're not supposed to switch back and forth between circles and not circles. But. i want lines over my circles sooo.
    // idk, maybe rewrite to use a triangle fan based thing for the circles instead?

    // doing lines now

    for(HexLine line : game->lines){
        float xStart, yStart, xEnd, yEnd;
        hexCoordToScreenPos(&xStart, &yStart, line.start, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
        hexCoordToScreenPos(&xEnd, &yEnd, line.end, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
        u32 clrToUse = game->victory ? clrGreen : clrBlack;
        C2D_DrawLine(xStart, yStart, clrToUse, xEnd, yEnd, clrToUse, 3, 0);
    }

    touchPosition touch;
    
    //Read the touch screen coordinates
    hidTouchRead(&touch);
    C2D_DrawRectangle(touch.px-5, touch.py-5, 0, 10, 10, clrPink, clrPink, clrPink, clrPink);

    if(touch.px > 0 && touch.py > 0){
        HexCoord onHex = screenPosToHexCoord(touch.px, touch.py, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
        float hexCentX, hexCentY;
        hexCoordToScreenPos(&hexCentX, &hexCentY, onHex, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
        C2D_DrawRectangle(hexCentX-5, hexCentY-5, 0, 10, 10, clrPink, clrPink, clrPink, clrPink);
    }


    C3D_FrameEnd(0);
};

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
}
void graphicsUninit(GfxObj* gfx){
    C2D_TextBufDelete(gfx->textBuffer);
    C2D_Fini();
	C3D_Fini();
	gfxExit();
}