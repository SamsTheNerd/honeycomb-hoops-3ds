#pragma once

#include "game.h"

#define MAKE_LEVEL(r, c, p) {.radius = r, .chats = c, .pieces = p}

std::vector<PuzzlePiece> emptyPieces;
Level testLevel1 = MAKE_LEVEL(2, "hii", ((std::vector<PuzzlePiece>){
    (PuzzlePiece){X_CROSS, 0, {0,0}},
    (PuzzlePiece){STRAIGHT_LINE, 0, {1,0}},
    (PuzzlePiece){NUMBER, 2, {2,0}},
    (PuzzlePiece){ROTATE_LINE, 0, {1,-1}}
}));