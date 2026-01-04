#include "game.h"
#include <map>
#include <vector>
#include <cstdio>
#include <algorithm>

bool validateGameSolution(Game* game){
    /**
     * need to check for:
     *  - lines all connecting + non intersecting (except for on bridges)
     *     - check for degree 2 on all except bridges
     *  - straight through
     *     - check for angle maybe? idk
     *  - rotated
     *     - do like straight but not
     *  - numbers
     *     - um. idk
     *  - x shapes
     *     - check for degree 4 and that each connection has a matching back connection
     * 
     */

    printf("enter!\n");
    // first let's collect our edges for easier lookup
    std::map<HexCoord, std::vector<HexCoord>> edges;
    int rad = game->level.radius;
    // for(int q = -rad; q <= rad; q++){
    //     for(int r = std::max(-rad, -q-rad); r <= std::min(rad, -q+rad); r++){
    //         HexCoord crd = {q, r};
    //         edges[crd]
    //     }
    // }
    if(game->lines.size() == 0) return false; // haven't even started!
    for(HexLine line : game->lines){
        edges[line.start].push_back(line.end-line.start);
        edges[line.end].push_back(line.start-line.end);
    }

    // iterate through all hexagons to check for closedness
    for(int q = -rad; q <= rad; q++){
        for(int r = std::max(-rad, -q-rad); r <= std::min(rad, -q+rad); r++){
            HexCoord crd = {q, r};
            auto pieceItr = game->level.pieces.find(crd);
            int deg = edges[crd].size();
            bool valid = deg == 2 || deg == 0 || (deg == 4 && pieceItr != game->level.pieces.end() && pieceItr->second.type == X_CROSS);
            if(!valid) return false;
        }
    }

    for(auto pieceAndCrd : game->level.pieces){
        PuzzlePiece piece = pieceAndCrd.second;
        HexCoord crd = pieceAndCrd.first;
        // for the ones where we care about line straightness (everything except for number)
        if(piece.type != NUMBER){
            std::vector<HexCoord> cons = edges[crd];
            bool isChill = true;
            for(HexCoord con : cons){
                bool hasStraightLine = (std::find(cons.begin(), cons.end(), con*-1) != cons.end());
                // straight and xcross need to have all straight lines (ie, each line must have a matching opposite)
                if(piece.type != ROTATE_LINE && !hasStraightLine) return false;
                // rotate cannot have any straight lines
                if(piece.type == ROTATE_LINE && hasStraightLine) return false; 
            }
        }
        if(piece.type == NUMBER){
            // idk figure out later?
        }
    }


    
    return true;
}