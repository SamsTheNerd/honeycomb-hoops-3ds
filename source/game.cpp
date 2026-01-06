#include "game.h"
#include <map>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <fstream>
#include <ios>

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
            if(pieceItr == game->level.pieces.end()){
                if(!(deg == 2 || deg == 0)) return false;
            } else {
                PuzzlePieceType type = pieceItr->second.type;
                if((type == STRAIGHT_LINE || type == ROTATE_LINE) && deg != 2) return false;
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

std::map<HexCoord, PuzzlePiece> parseLevelStr(std::string lvlStr, int rad){
    // ok so i think we're just gonna parse through and read only periods, O, K, and X
    // we'll just kinda increment along whenever we hit each of those?

    // hard part is keeping track of the coordinates
    // we start at (0, -rad) and go left (+1, 0) rad + 1 times
    // then we start the next row at (-1, -rad+1) and go left rad+2 times
    // we do this (-i, -rad+i) until the longest row (starting at (-rad, 0) then we start decreasing
    // so (-rad, +j) with rows length 2rad+1-j

    // maybe we can standardize the "move back" behavior to avoid having two loops? 

    static std::vector<char> charsWeCaresAbout = {'.', 'O', 'X', 'K', '0', '1', '2', '3', '4', '5', '6'};

    std::map<HexCoord, PuzzlePiece> pieces;

    int strIdx = 0;
    for(int i = -rad; i <= rad; i++){
        int rowLen = 2*rad + 1 - abs(i);
        // int initQ = std::max(-rad, rad+std::min(i,0)); // starts at 0 decreasing until it hits -rad and then 
        int initQ = i >= 0 ? -rad : -rad-i;
        /**
         * -rad => 0
         * -rad + 1 => -1
         * 0 => -rad
         * >0 => -rad
         */

        for(int j = 0; j < rowLen; j++){
            HexCoord crd = {initQ + j, i};
            printf("(%d, %d)", crd.q, crd.r);

            // eat junk untl we find a character we care about
            while(std::find(charsWeCaresAbout.begin(), charsWeCaresAbout.end(), lvlStr[strIdx]) == charsWeCaresAbout.end()){
                // printf("ignoring %c\n", lvlStr[strIdx]);
                strIdx++;
                if(strIdx >= lvlStr.size()) return pieces;
            }
            char nextChar = lvlStr[strIdx];
            // printf("\trelevant char: %c | strIdx = %d\n", nextChar, strIdx); 
            strIdx++;
            if(nextChar == '.') continue;
            if(nextChar == 'O'){ pieces[crd] = (PuzzlePiece){ .type = STRAIGHT_LINE, .position = crd}; }
            else if(nextChar == 'X'){ pieces[crd] = (PuzzlePiece){ .type = X_CROSS, .position = crd}; }
            else if(nextChar == 'K'){ pieces[crd] = (PuzzlePiece){ .type = ROTATE_LINE, .position = crd}; }
            else { 
                pieces[crd] = (PuzzlePiece){ .type = NUMBER, .data=(nextChar - '0' ), .position = crd}; 
            }
        }
        printf("\n");
    }
    return pieces;
}

// returns an empty list if there's any IO problems i guess?
std::vector<Level> parsePuzzlePack(std::string fileName){
    std::ifstream puzFile(fileName, std::ios::in);
    if(!puzFile.is_open()) return {};
    std::string line;

    std::vector<Level> levels;

    bool hasPuzzle = true;
    // loop for each puzzle
    while(hasPuzzle){
        // first get the radius
        getline (puzFile,line);
        int rad = std::stoi(line);
        std::string puzzleRules = "";
        // read in the rules
        for(int i = 0; i < rad*2+1;i++){
            getline(puzFile, line);
            puzzleRules += line;
        }
        printf("%s\n", puzzleRules.c_str());

        auto pieceMap = parseLevelStr(puzzleRules, rad);

        std::string sidebar = "";
        getline (puzFile,line);
        while(line != "==ENDPUZZLE=="){
            sidebar += (line + "\n");
            getline (puzFile,line);
        }

        levels.push_back({rad, sidebar, pieceMap});

        // incredibly janky lol
        if(!getline(puzFile, line)) hasPuzzle = false;
    }
    return levels;
}