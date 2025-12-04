#include "stdio.h"
#include "defs.h"
#include "string.h"
#include "stdlib.h"

#define INPUTBUFFER 400 * 6

void ParseGo(char *line, S_HASHTABLE *table, Board_Struc *pos) {
    int depth = -1;
    char *ptr = NULL;

    if ((ptr = strstr(line,"depth"))) {
        depth = atoi(ptr + 6);
    } else {
        depth = 6; // Default depth if none specified (for timed games)
    }

    printf("info string Thinking at depth %d...\n", depth);
    SearchPosition(pos, depth);
}

void ParsePosition(char* lineIn, Board_Struc *pos) {
    lineIn += 9;
    char *ptrChar = lineIn;
    int move;

    if(strncmp(lineIn, "startpos", 8) == 0){
        fenfunc(START_FEN, pos);
    } else {
        ptrChar = strstr(lineIn, "fen");
        if(ptrChar == NULL) {
            fenfunc(START_FEN, pos);
        } else {
            ptrChar += 4;
            fenfunc(ptrChar, pos);
        }
    }

    ptrChar = strstr(lineIn, "moves");
    if(ptrChar != NULL) {
        ptrChar += 6;
        while(*ptrChar) {
            move = ParseMove(ptrChar, pos);
            if(move == NO_MOVE) break;
            MakeMove(pos, move);
            pos->ply = 0; // Reset ply count for the new move
            
            while(*ptrChar && *ptrChar!= ' ') ptrChar++;
            ptrChar++;
        }
    }
}

void Uci_Loop(Board_Struc *pos, S_HASHTABLE *table) {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    char line[INPUTBUFFER];

    while (TRUE) {
        memset(&line[0], 0, sizeof(line));
        fflush(stdout);
        
        if (!fgets(line, INPUTBUFFER, stdin))
            continue;

        if (line[0] == '\n')
            continue;

        if (!strncmp(line, "isready", 7)) {
            printf("readyok\n");
            continue;
        } else if (!strncmp(line, "position", 8)) {
            ParsePosition(line, pos);
        } else if (!strncmp(line, "ucinewgame", 10)) {
            ParsePosition("position startpos\n", pos);
        } else if (!strncmp(line, "go", 2)) {
            ParseGo(line, table, pos);
        } else if (!strncmp(line, "quit", 4)) {
            break;
        } else if (!strncmp(line, "uci", 3)) {
            printf("id name AutoChess 1.0\n");
            printf("id author Team\n");
            printf("uciok\n");
        }
    }
}