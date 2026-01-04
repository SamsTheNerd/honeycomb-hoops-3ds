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
     *     - there's only like,, 6 possible relevant lines, can just hardcore that to get like,, effectively a 6 long binary string. 
     *     - then just check for longest string of them? 
     *  - x shapes
     *     - check for degree 4 and that each connection has a matching back connection
     *  - check for connectivity
     *     - bfs and verify all lines/touched hexagons are reachable
     */

    if(game->lines.size() == 0) return false; // haven't even started!

    // first let's collect our edges for easier lookup
    std::map<HexCoord, std::vector<HexCoord>> edges;
    int rad = game->level.radius;
    for(HexLine line : game->lines){
        edges[line.start].push_back(line.end-line.start);
        edges[line.end].push_back(line.start-line.end);
    }

    // iterate through all hexagons to check for closedness and proper degree stuffs
    for(int q = -rad; q <= rad; q++){
        for(int r = std::max(-rad, -q-rad); r <= std::min(rad, -q+rad); r++){
            HexCoord crd = {q, r};
            auto pieceItr = game->level.pieces.find(crd);
            int deg = edges[crd].size();
            if(pieceItr == level->pieces.end()){
                if(!(deg == 2 || deg == 0)) return false;
            } else {
                PuzzlePieceType type = pieceItr->second.type;
                if(type == STRAIGHT_LINE || type == ROTATE_LINE && deg != 2) return false;
                if(type == X_CROSS && deg != 4) return false;
                if(type == NUMBER && deg != 0) return false;
            }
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
            int numGoal = piece.data;
            HexCoord crd = piece.position;
            // offsets
            static std::vector<HexCoord> aroundyCircle({
                {1,-1}, {1,0}, {0,1}, {-1,1}, {-1,0}, {0,-1}, {1,-1}
            });
            // go through and check for connections
            std::vector<int> segments;
            int beginSeg = -1;
            int runningSeg = 0;
            for(int i = 0; i < aroundyCircle.size()-1; i++){
                HexLine line = validateHexLine(crd + aroundyCircle[i], crd + aroundyCircle[i+1]);
                bool hasLine = find(game->lines.begin(), game->lines.end(), line) != game->lines.end();
                if(hasLine){ // if we have a line just keep going
                    runningSeg++;
                } else {
                    // line is out! time to either add the segment, not do that (if its zero), or note it until we're done
                    if(beginSeg == -1){ // note it down until we're done
                        beginSeg = runningSeg;
                        runningSeg = 0;
                    }
                    if(runningSeg != 0){ // add the segment if it exists
                        segments.push_back(runningSeg);
                        runningSeg = 0;
                    }
                }
            }
            if(beginSeg == -1){ // all wrapped around
                segments.push_back(runningSeg);
            } else if(runningSeg + beginSeg > 0){ // deal with our last segment
                segments.push_back(runningSeg + beginSeg);
            }
            int maxRun = 0;
            for(int segLen : segments){
                if(segLen > maxRun) maxRun = segLen;
            }
            if(maxRun != numGoal) return false;
        }
    }


    
    return true;
}