#include "stdio.h"
#include "defs.h"
#include "string.h"

char *prtStr(const int move) {
    static char Sqstr[3];
    int file = FileBrd[move];
    int rank = RankBrd[move];
    sprintf(Sqstr, "%c%c", ('a'+file), ('1'+rank));
    return Sqstr;
}

char *PrMove(const int move) {
    static char MvStr[6]; 
    if (move == 0) return "0000";

    int ff = FileBrd[FROMSQ(move)];
    int rf = RankBrd[FROMSQ(move)];
    int ft = FileBrd[TOSQ(move)];
    int rt = RankBrd[TOSQ(move)];

    int promoted = PROMOTED(move);

    if(promoted) {
        char pchar = 'q';
        if(IsKn(promoted)) pchar = 'n';
        else if(IsRQ(promoted) && !IsBQ(promoted)) pchar = 'r';
        else if(!IsRQ(promoted) && IsBQ(promoted)) pchar = 'b';
        sprintf(MvStr, "%c%c%c%c%c", ('a'+ff), ('1'+rf), ('a'+ft), ('1'+rt), pchar);
    } else {
        sprintf(MvStr, "%c%c%c%c", ('a'+ff), ('1'+rf), ('a'+ft), ('1'+rt));
    }
    return MvStr;
}

void PrintMoveList(const S_MOVELIST *list) {
    int index = 0;
    int score = 0;
    int move = 0;
    
    printf("MoveList: %d moves\n", list->count);
    
    for(index = 0; index < list->count; index++) {
        move = list->moves[index].move;
        score = list->moves[index].score;
        printf("Move:%d > %s (score:%d)\n", index+1, PrMove(move), score);
    }
    printf("MoveList Total: %d Moves\n\n", list->count);
}

// CRITICAL: Parses a string move (e.g. "e2e4") into the internal integer format
int ParseMove(char *ptrChar, Board_Struc *pos) {
    if(ptrChar[1] > '8' || ptrChar[1] < '1') return NO_MOVE;
    if(ptrChar[3] > '8' || ptrChar[3] < '1') return NO_MOVE;
    if(ptrChar[0] > 'h' || ptrChar[0] < 'a') return NO_MOVE;
    if(ptrChar[2] > 'h' || ptrChar[2] < 'a') return NO_MOVE;

    int from = FR2SQ(ptrChar[0] - 'a', ptrChar[1] - '1');
    int to = FR2SQ(ptrChar[2] - 'a', ptrChar[3] - '1');

    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);
    int MoveNum = 0;
    int Move = 0;
    int PromPce = EMPTY;

    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        Move = list->moves[MoveNum].move;
        if(FROMSQ(Move) == from && TOSQ(Move) == to) {
            PromPce = PROMOTED(Move);
            if(PromPce != EMPTY) {
                // Handle Promotion notation (e.g., e7e8q)
                if(IsRQ(PromPce) && !IsBQ(PromPce) && ptrChar[4] == 'r') return Move;
                if(!IsRQ(PromPce) && IsBQ(PromPce) && ptrChar[4] == 'b') return Move;
                if(IsRQ(PromPce) && IsBQ(PromPce) && ptrChar[4] == 'q') return Move;
                if(IsKn(PromPce) && ptrChar[4] == 'n') return Move;
                continue;
            }
            return Move;
        }
    }
    return NO_MOVE;
}