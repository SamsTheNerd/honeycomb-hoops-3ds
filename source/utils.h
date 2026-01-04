#pragma once

// axial coordinates, pointy top. trying to match petra's implementation but we'll see.
struct HexCoord{
    int q;
    int r;

    bool operator==(const HexCoord& other) const { return q == other.q && r == other.r; };
    bool operator!=(const HexCoord& other) const { return q != other.q || r != other.r; };
    bool operator<(const HexCoord& other) const { return q < other.q || (q == other.q && r < other.r); };
    HexCoord operator+(const HexCoord& other) const { return {q + other.q, r + other.r}; };
    HexCoord operator-(const HexCoord& other) const { return {q - other.q, r - other.r}; };
    HexCoord operator*(const int s) const { return {q * s, r * s}; };
};
// typedef struct HexCoord HexCoord;

// RI: (start.q < end.q || (start.q == end.q && start.r < end.r)) && (start and end are adjacent)
struct HexLine{
    HexCoord start;
    HexCoord end;

    bool operator==(const HexLine& other) const { return start == other.start && end == other.end; };
    bool operator!=(const HexLine& other) const { return start != other.start || end != other.end; };
};

// reorganizes them to be in Proper Order. idk what it should do if the distance is invalid? whatever, ignore for now shrug emoji
HexLine validateHexLine(HexCoord start, HexCoord end);

int hexDistance(HexCoord a, HexCoord b);

// typedef struct HexLine HexLine;

// given the total height of the game and the radius of the map it gives the height of the small hexagons
float innerHexRadius(int hexRadius, float screenHeight);

void hexCoordToScreenPos(float *screenX, float *screenY, HexCoord coord, float xOrigin, float yOrigin, int hexRadius, float screenHeight);

HexCoord screenPosToHexCoord(float screenX, float screenY, float xOrigin, float yOrigin, int hexRadius, float screenHeight);