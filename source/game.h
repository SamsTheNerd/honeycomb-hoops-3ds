#pragma once

#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <set>
#include <map>
#include "utils.h"

enum PuzzlePieceType{
    STRAIGHT_LINE, // open circle
    ROTATE_LINE, // closed circle
    X_CROSS, // square
    NUMBER // take a guess
};
// typedef enum PuzzlePieceType PuzzlePieceType;

struct PuzzlePiece{
    PuzzlePieceType type;
    int data;
    HexCoord position;
};
// typedef struct PuzzlePiece PuzzlePiece;


struct Level{
    int radius;
    std::string chats;
    std::map<HexCoord, PuzzlePiece> pieces;
};
// typedef struct Level Level;

struct Game{
    Level level;
    std::vector<HexLine> lines;
    bool victory;
};
// typedef struct Game Game;

bool validateGameSolution(Game* game);

std::map<HexCoord, PuzzlePiece> parseLevelStr(std::string lvlStr, int rad);

std::vector<Level> parsePuzzlePack(std::string fileName);