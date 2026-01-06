#include "gamestates.h"
#include <algorithm>
#include <chrono>

optional<GameState*> SplashState::tick(GlobalGameData* gameData){
    // touchPosition touchPos;
    // hidTouchRead(&touchPos);
    LevelSelectState* newState = new LevelSelectState();
    if(hidKeysHeld()) return newState;
    return {};
}

void SplashState::draw(GfxObj* gfx, GlobalGameData* gameData){
    C3D_RenderTarget* topScreen = gfx->topScreen;

    // C2D_SpriteFromSheet(&sprite->spr, spriteSheet, rand() % numImages);
    // C2D_SpriteSetCenter(&sprite->spr, 0.5f, 0.5f);
    // C2D_SpriteSetPos(&sprite->spr, rand() % SCREEN_WIDTH, rand() % SCREEN_HEIGHT);

    u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
    u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    C2D_TextBufClear(gfx->textBuffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, clrWhite);
    C2D_SceneBegin(topScreen);

    // is there a better way to load an image idk?
    C2D_Sprite splashSprite;
    C2D_SpriteFromSheet(&splashSprite, gfx->spritesheet, 0);
    // C2D_DrawImageAt(splashSprite.image, 0, 0, 0);
    C2D_SpriteSetPos(&splashSprite, 0, 0);
    C2D_DrawSprite(&splashSprite);

    // size_t numImages = C2D_SpriteSheetCount(gfx->spritesheet);
    // static C2D_Text textObj;
    // C2D_TextParse(&textObj, gfx->textBuffer, std::to_string(numImages).c_str());
    // C2D_DrawText(&textObj, 0, 20, 20, 0, 0.5, 0.5);

    C3D_FrameEnd(0);
};




optional<GameState*> LevelSelectState::tick(GlobalGameData* gameData){
    touchPosition touchPos;
    hidTouchRead(&touchPos);

    if(touchPos.py > 0){ // touching the screen! 
        if(this->touchdownPointY == -1){ // if this is the first touch then record that
            printf("touchdown (%d, %d)\n", touchPos.px, touchPos.py);
            this->touchdownPointX = touchPos.px;
            this->touchdownPointY = touchPos.py;
        }
        this->lastTouchY = touchPos.py;
        this->lastTouchX = touchPos.px;
    } else { // not touching the screen!
        uint64_t currentTime = duration_cast<chrono::milliseconds>(chrono::system_clock::now().time_since_epoch()).count();
        if(this->touchdownPointY != -1){ // we were touching it before so we should prob do something
            printf("uppies! (%d, %d)\n", touchPos.px, touchPos.py);
            if(currentTime-this->lastUpTime < 500 
                && abs(touchdownPointX-lastTouchX) < 10 
                && abs(touchdownPointY-lastTouchY) < 10
            ){
                PuzzleGameState* newPuzzle = new PuzzleGameState();
                newPuzzle->game = {gameData->levels[0], {}, false};
                return newPuzzle;
            }
            // set the scroll offset
            this->scrollOffset += (this->lastTouchY - touchdownPointY);
            this->touchdownPointX = -1;
            this->touchdownPointY = -1;
            this->lastTouchX = -1;
            this->lastTouchY = -1;
        }
        this->lastUpTime = currentTime;
    }

    return {};
}

void LevelSelectState::draw(GfxObj* gfx, GlobalGameData* gameData){
    C3D_RenderTarget* topScreen = gfx->topScreen;
    C3D_RenderTarget* bottomScreen = gfx->bottomScreen;
    u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
    u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    C2D_TextBufClear(gfx->textBuffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, clrWhite);
    C2D_SceneBegin(topScreen);

    // static C2D_Text textObj;
    // C2D_TextParse(&textObj, gfx->textBuffer, "levels:");
    // C2D_DrawText(&textObj, 0, 20, 20, 0, 0.5, 0.5);

    C2D_Sprite splashSprite;
    C2D_SpriteFromSheet(&splashSprite, gfx->spritesheet, 0);
    // C2D_DrawImageAt(splashSprite.image, 0, 0, 0);
    C2D_SpriteSetPos(&splashSprite, 0, 0);
    C2D_DrawSprite(&splashSprite);

    C2D_TargetClear(bottomScreen, clrWhite);
    C2D_SceneBegin(bottomScreen);

    int currentScrollOffset = this->scrollOffset;
    if(this->lastTouchY != -1 && this->touchdownPointY != -1){
        currentScrollOffset += (this->lastTouchY - this->touchdownPointY);
    }

    for(int i = 0; i < gameData->levels.size()-6; i++){
    // for(int i = 0; i < ; i++){
        Game game = {gameData->levels[i], {}, false};
        drawPuzzle(gfx, &game, BOTTOM_SCREEN_WIDTH/6 * (1 + (i % 3) * 2), SCREEN_HEIGHT/6 * (1 + (i / 3) * 2.25) + currentScrollOffset, SCREEN_HEIGHT/3, clrBlack, clrWhite);
    }

    drawCursor();

    C3D_FrameEnd(0);
};




optional<GameState*> PuzzleGameState::tick(GlobalGameData* gameData){
    //Read the touch screen coordinates

    if(hidKeysHeld() & KEY_SELECT){
        return new LevelSelectState();
    }

    touchPosition touch;
    hidTouchRead(&touch);
    if(touch.px <= 0 || touch.py <= 0){
        isDrawing = false;
    } else {
        HexCoord onHex = screenPosToHexCoord(touch.px, touch.py, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, game.level.radius, SCREEN_HEIGHT/2);
        if(hexDistance({0,0}, onHex) <= game.level.radius){
            // printf("onHex (q: %d, r: %d) | last (q: %d, r: %d) | isDrawing: %d\n", onHex.q, onHex.r, lastPosition.q, lastPosition.r, isDrawing);
            if(isDrawing && onHex != lastPosition){
                // we've moved! update our lines
                if(hexDistance(onHex, lastPosition) == 1){
                    HexLine line = validateHexLine(onHex, lastPosition);
                    auto alreadyInThereItr = std::find(game.lines.begin(), game.lines.end(), line);
                    if(alreadyInThereItr != game.lines.end()){
                        game.lines.erase(alreadyInThereItr);
                    } else {
                        game.lines.push_back(line);
                    }
                    game.victory = validateGameSolution(&game);
                }
            }
            isDrawing = true;
            lastPosition = onHex;
        } else {
            isDrawing = false;
        }
    }
    return {};
}

void PuzzleGameState::draw(GfxObj* gfx, GlobalGameData* gameData){
    C3D_RenderTarget* topScreen = gfx->topScreen;
    C3D_RenderTarget* bottomScreen = gfx->bottomScreen;
    u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
    u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    u32 clrGreen = C2D_Color32(0x43, 0x9f, 0x43, 0xA0);
    C2D_TextBufClear(gfx->textBuffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_TargetClear(topScreen, clrWhite);
    C2D_SceneBegin(topScreen);
    
    static C2D_Text textObj;
    C2D_TextParse(&textObj, gfx->textBuffer, game.level.chats.c_str());
    C2D_DrawText(&textObj, 0, 20, 20, 0, 0.5, 0.5);
    
    C2D_TargetClear(bottomScreen, clrWhite);
    C2D_SceneBegin(bottomScreen);
    
    drawPuzzle(gfx, &game, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, SCREEN_HEIGHT, clrBlack, clrWhite);

    drawCursor();

    // if(touch.px > 0 && touch.py > 0){
    //     HexCoord onHex = screenPosToHexCoord(touch.px, touch.py, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
    //     float hexCentX, hexCentY;
    //     hexCoordToScreenPos(&hexCentX, &hexCentY, onHex, BOTTOM_SCREEN_WIDTH/2, SCREEN_HEIGHT/2, rad, SCREEN_HEIGHT/2);
    //     C2D_DrawRectangle(hexCentX-5, hexCentY-5, 0, 10, 10, clrPink, clrPink, clrPink, clrPink);
    // }


    C3D_FrameEnd(0);
}