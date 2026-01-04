#pragma once

#include "game.h"

#define MAKE_LEVEL(r, c, p) {.radius = r, .chats = c, .pieces = p}

std::vector<PuzzlePiece> emptyPieces;
Level testLevel1 = MAKE_LEVEL(2, "bwep :3", ((std::map<HexCoord, PuzzlePiece>){
    {{0,0}, (PuzzlePiece){X_CROSS, 0, {0,0}}}
    // (PuzzlePiece){STRAIGHT_LINE, 0, {1,0}},
    // (PuzzlePiece){NUMBER, 2, {2,0}},
    // (PuzzlePiece){ROTATE_LINE, 0, {1,-1}}
}));

Level testLevel2 = MAKE_LEVEL(2, "Non Numbers Test", ((std::map<HexCoord, PuzzlePiece>){
    {{0,0}, (PuzzlePiece){STRAIGHT_LINE, 0, {0,0}}},
    {{0,-1}, (PuzzlePiece){X_CROSS, 0, {0,-1}}},
    {{1,-2}, (PuzzlePiece){STRAIGHT_LINE, 0, {1,-2}}},
    {{-2,1}, (PuzzlePiece){STRAIGHT_LINE, 0, {-2,1}}},
    {{0,2}, (PuzzlePiece){ROTATE_LINE, 0, {0,2}}},
}));