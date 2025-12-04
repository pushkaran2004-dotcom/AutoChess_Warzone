#include "stdio.h"
#include "defs.h"

#define MIRROR120(sq) (119 - (sq))

/* PSTs are optimized for piece values (P=100, N=325, etc.) */

/* Simple Position bonus for Pawns */
const int PawnTable[120] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  5, 10, 10, 10, 10,  5,  0,  0,  0,
    0,  5, 10, 20, 20, 10,  5,  0,  0,  0,
    0,  5,  5, 10, 10,  5,  5,  0,  0,  0,
    0, 10, 20, 30, 30, 20, 10,  0,  0,  0,
    0, 50, 50, 50, 50, 50, 50,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

/* PST: Knights prefer the center */
const int KnightTable[120] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0, -10,  0,  0,  0,  0,  0,-10,  0,  0,
    0,   0,  0,  5,  5,  0,  0,  0,  0,  0,
    0,   0,  5, 10, 10,  5,  0,  0,  0,  0,
    0,   0,  5, 10, 10,  5,  0,  0,  0,  0,
    0,   0,  0,  5,  5,  0,  0,  0,  0,  0,
    0, -10,  0,  0,  0,  0,  0,-10,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

/* PST: Bishops prefer long diagonals */
const int BishopTable[120] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0, -10,  0,  0,  0,  0,  0,-10,  0,  0,
    0,   0,  0,  5,  5,  0,  0,  0,  0,  0,
    0,   0,  5,  5,  5,  5,  0,  0,  0,  0,
    0,   0,  5, 10, 10,  5,  0,  0,  0,  0,
    0,   0,  0,  5,  5,  0,  0,  0,  0,  0,
    0, -10,  0,  0,  0,  0,  0,-10,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

/* PST: Rooks like the 7th rank */
const int RookTable[120] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  5,  5,  0,  0,  0,  0,  0,
    0, -5,  0,  0,  0,  0,  0, -5,  0,  0,
    0, -5,  0,  0,  0,  0,  0, -5,  0,  0,
    0, -5,  0,  0,  0,  0,  0, -5,  0,  0,
    0,  5, 10, 10, 10, 10, 10,  5,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

/* PST: King safety/endgame position */
const int KingTable[120] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0, 20, 30, 10,  0,  0, 10, 30, 20,  0,
    0, 20, 20,  0,  0,  0,  0, 20, 20,  0,
    0, -10,-20,-20,-20,-20,-20,-10, 0,  0,
    0, -20,-30,-30,-40,-40,-30,-20, 0,  0,
    0, -30,-40,-40,-50,-50,-40,-30, 0,  0,
    0, -30,-40,-40,-50,-50,-40,-30, 0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

int EvalPosition(const Board_Struc *pos) {
    int pce;
    int sq;
    int pceNum;
    // Base Material Score (using extern PieceVal array from data.c)
    int score = pos->material[WHITE] - pos->material[BLACK];
    
    // --- White Pieces (Add Positional Score) ---
    pce = wP; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score += PawnTable[sq]; }
    pce = wN; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score += KnightTable[sq]; }
    pce = wB; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score += BishopTable[sq]; }
    pce = wR; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score += RookTable[sq]; }
    pce = wK; if(pos->pceNum[pce] != 0) { sq = pos->piecelist[pce][0]; score += KingTable[sq]; }

    // --- Black Pieces (Subtract Positional Score and Mirror) ---
    pce = bP; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score -= PawnTable[MIRROR120(sq)]; }
    pce = bN; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score -= KnightTable[MIRROR120(sq)]; }
    pce = bB; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score -= BishopTable[MIRROR120(sq)]; }
    pce = bR; for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) { sq = pos->piecelist[pce][pceNum]; score -= RookTable[MIRROR120(sq)]; }
    pce = bK; if(pos->pceNum[pce] != 0) { sq = pos->piecelist[pce][0]; score -= KingTable[MIRROR120(sq)]; }
    
    // Return score relative to side to move (Negamax convention)
    if(pos->side == WHITE) return score;
    return -score;
}