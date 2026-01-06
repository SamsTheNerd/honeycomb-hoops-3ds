#pragma once

#include "graphics.h"
#include <optional>

using namespace std;

struct GlobalGameData{
    std::vector<Level> levels;
};

class GameState{
    public:
        virtual optional<GameState*> tick(GlobalGameData* gameData){return {}; }; // return the new gamestate? either just the self to continue or construct a new gamestate? i guess?
        virtual void draw(GfxObj* gfx, GlobalGameData* gameData){
            C3D_RenderTarget* topScreen = gfx->topScreen;
            u32 clrBlack = C2D_Color32(0x0, 0x0, 0x0, 0xFF);
            u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
            C2D_TextBufClear(gfx->textBuffer);
            C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
            C2D_TargetClear(topScreen, clrWhite);
            C2D_SceneBegin(topScreen);

            static C2D_Text textObj;
            C2D_TextParse(&textObj, gfx->textBuffer, "should not happen");
            C2D_DrawText(&textObj, 0, 20, 20, 0, 0.5, 0.5);

            C3D_FrameEnd(0);
        };
};

class SplashState : public GameState {
    public:
        optional<GameState*> tick(GlobalGameData* gameData) override; 
        void draw(GfxObj* gfx, GlobalGameData* gameData) override;
};

class LevelSelectState : public GameState {
    public:
        int focusedLevel = 0;
        int scrollOffset = 0;
        int touchdownPointX = -1;
        int touchdownPointY = -1;
        int lastTouchX = -1;
        int lastTouchY = -1;
        uint64_t lastUpTime = 0;

        optional<GameState*> tick(GlobalGameData* gameData) override; 
        void draw(GfxObj* gfx, GlobalGameData* gameData) override;
};

class PuzzleGameState : public GameState {
    public:
        HexCoord lastPosition;
	    bool isDrawing = false;
        Game game;

        optional<GameState*> tick(GlobalGameData* gameData) override; 
        void draw(GfxObj* gfx, GlobalGameData* gameData) override;
};