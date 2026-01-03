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


// given the total height of the game and the radius of the map it gives the height of the small hexagons
float innerHexRadius(int hexRadius, float screenHeight){
    return screenHeight / (1 + (1.5*hexRadius));
}

void hexCoordToScreenPos(float *screenX, float *screenY, HexCoord coord, float xOrigin, float yOrigin, int hexRadius, float screenHeight){
    // hex to cartesian
    float x = (sqrt(3) * coord.q  +  sqrt(3)/2 * coord.r);
    float y = (                         3.0/2 * coord.r);
    // scale cartesian coordinates
    float size = innerHexRadius(hexRadius, screenHeight);
    (*screenX) = x * size + xOrigin;
    (*screenY) = y * size + yOrigin;
}

void drawGame(C3D_RenderTarget* topScreen, C3D_RenderTarget* bottomScreen, Game* game){
    u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
    u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, clrWhite);
    C2D_SceneBegin(topScreen);

    C2D_TextBuf textBuf = C2D_TextBufNew(128);
    static C2D_Text textObj;
    C2D_TextParse(&textObj, textBuf, game->level.chats);
    C2D_DrawText(&textObj, 0, 20, 20, 0, 1, 1);
    
    // C2D_DrawTriangle(50 / 2, SCREEN_HEIGHT - 50, clrWhite, 
	// 		0,  SCREEN_HEIGHT, clrBlack,
	// 		50, SCREEN_HEIGHT, clrBlack, 0);
    // C2D_DrawLine(20, 20, clrBlack, 150, 100, clrBlack, 5, 0);
    // C2D_DrawRectangle(TOP_SCREEN_WIDTH - 50, 0, 0, 50, 50, clrBlack,clrBlack,clrBlack,clrBlack);
    // C2D_DrawCircleSolid(TOP_SCREEN_WIDTH - 25, SCREEN_HEIGHT - 25, 0, 25, clrBlack);
        
    // C3D_FrameEnd(0);

    // C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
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
        
    for(PuzzlePiece piece : game->level.pieces){
        if(piece.type == X_CROSS){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            C2D_DrawRectSolid(screenX - squareRad, screenY - squareRad, 0, squareRad * 2, squareRad * 2, clrBlack);
        } else if(piece.type == NUMBER){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            // this text stuff could/should prob be moved out of the loop
            C2D_TextBuf numTextBuf = C2D_TextBufNew(8);
            C2D_Text numText;
            C2D_TextParse(&numText, numTextBuf, std::to_string(piece.data).c_str());
            C2D_TextOptimize(&numText);
            float textWidthDef, textHeightDef;
            C2D_TextGetDimensions(&numText, 1, 1, &textWidthDef, &textHeightDef);
            float textScale = textHeightIdeal / textHeightDef;
            float actualWidth = textWidthDef * textScale;
            C2D_DrawText(&numText, 0, screenX - (actualWidth/2) + 2, screenY - (textHeightIdeal/2) + 2, 0, textScale, textScale);
        }
        // do the circles later for performance?
    }

    // circles now
    for(PuzzlePiece piece : game->level.pieces){
        if(piece.type == STRAIGHT_LINE){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            // C2D_DrawRectSolid(screenX - squareRad, screenY - squareRad, 0, squareRad * 2, squareRad * 2, clrBlack);
            C2D_DrawCircle(screenX, screenY, 100, circRad, clrBlack, clrBlack, clrBlack, clrBlack);
        } else if(piece.type == ROTATE_LINE){
            float screenX, screenY;
            hexCoordToScreenPos(&screenX, &screenY, piece.position, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
            C2D_DrawCircleSolid(screenX, screenY, 100, circRad, clrBlack);
        }
        // do the circles later for performance?
    }

    C2D_DrawCircle(BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 100, BOTTOM_SCREEN_WIDTH/2, clrBlack, clrBlack, clrBlack, clrBlack);

    // C2D_TextBuf textBuf = C2D_TextBufNew(128);
    // static C2D_Text textObj;
    // C2D_TextParse(&textObj, textBuf, "hiiii");
    // C2D_DrawText(&textObj, 0, 20, 20, 0, 1, 1);
    // C2D_DrawLine(20, 20, clrBlack, 150, 100, clrBlack, 5, 0);

    // drawHexagonOutline(BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, SCREEN_HEIGHT/2, 0, clrBlack, 1);

    C3D_FrameEnd(0);
};