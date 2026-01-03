#pragma once
// axial coordinates, pointy top. trying to match petra's implementation but we'll see.
struct HexCoord{
    int q;
    int r;
};
// typedef struct HexCoord HexCoord;

// RI: (start.q < end.q || (start.q == end.q && start.r < end.r)) && (start and end are adjacent)
struct HexLine{
    HexCoord start;
    HexCoord end;
};
// typedef struct HexLine HexLine;

