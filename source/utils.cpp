#include "utils.h"
#include <cmath>
#include <cstdio>


// reorganizes them to be in Proper Order. idk what it should do if the distance is invalid? whatever, ignore for now shrug emoji
HexLine validateHexLine(HexCoord start, HexCoord end){
    if(start.q < end.q || (start.q == end.q && start.r < end.r)){
        return (HexLine){start, end};
    } else {
        return (HexLine){end, start};
    }
}

int hexDistance(HexCoord a, HexCoord b){
    int dq = a.q - b.q;
    int dr = a.r - b.r;
    return (std::abs(dq)
          + std::abs(dq + dr)
          + std::abs(dr)) / 2;
}

void axial_round(float q, float r, int* nq, int* nr){
    float s = -q -r;
    float rq = round(q);
    float rr = round(r);
    float rs = round(s);

    float q_diff = fabs(q - rq);
    float r_diff = fabs(r - rr);
    float s_diff = fabs(s - rs);

    (*nq) = rq;
    (*nr) = rr;
    int ns = rs;
    if(q_diff > r_diff && q_diff > s_diff){
        (*nq) = -(*nr)-ns;
    } else if (r_diff > s_diff){
        (*nr) = -(*nq)-ns;
    } else {
        ns = -(*nq)-(*nr);
    }
}

// typedef struct HexLine HexLine;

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

HexCoord screenPosToHexCoord(float screenX, float screenY, float xOrigin, float yOrigin, int hexRadius, float screenHeight){
    float size = innerHexRadius(hexRadius, screenHeight);
    // invert the scaling
    float x = (screenX-xOrigin) / size;
    float y = (screenY-yOrigin) / size;
    // cartesian to hex
    float q = (sqrt(3)/3.0 * x  -  1.0/3 * y);
    float r = (                  2.0/3 * y);
    int roundQ, roundR;
    axial_round(q, r, &roundQ, &roundR);
    return (HexCoord){roundQ, roundR};
}

