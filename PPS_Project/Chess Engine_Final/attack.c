#include "stdio.h"
#include "defs.h"

/* Directions for non-sliding pieces on a 120-square board */
const int KnDir[8] = { -8, -19, -21, -12, 8, 19, 21, 12};
const int RkDir[4] = { -1, -10, 1, 10 };
const int BiDir[4] = { -9, -11, 11, 9 };
const int KiDir[8] = { -1, -10, 1, 10, -9, -11, 11, 9 };

int SqAttacked(const int sq , const int side , const Board_Struc *pos) {
    int pce, dir, t_sq, index;

    ASSERT(SqOnBoard(sq));
    ASSERT(sideValid(side));

    // 1. Pawns/Soldiers
    if(side == WHITE) {
        if(pos->pieces[sq-11] == wP || pos->pieces[sq-9] == wP) return TRUE;
    } else {
        if(pos->pieces[sq+11] == bP || pos->pieces[sq+9] == bP) return TRUE;
    }
    
    // 2. KNIGHTS/HORSES
    for(index = 0 ; index < 8 ; index++) {
        pce = pos->pieces[sq + KnDir[index]];
        if( pce != OFFBOARD && IsKn(pce) && PieceCol[pce] == side) return TRUE;
    }

    // 3. ROOKS/QUEENS (Straight Attacks)
    for(index = 0; index < 4; ++index) {
        dir = RkDir[index];
        t_sq = sq + dir;
        pce = pos->pieces[t_sq];
        while(pce != OFFBOARD) {
            if(pce != EMPTY) {
                if(IsRQ(pce) && PieceCol[pce] == side) return TRUE;
                break;
            }
            t_sq += dir;
            pce = pos->pieces[t_sq];
        }
    }

    // 4. BISHOPS/QUEENS (Diagonal Attacks)
    for(index = 0; index < 4; ++index) {
        dir = BiDir[index];
        t_sq = sq + dir;
        pce = pos->pieces[t_sq];
        while(pce != OFFBOARD) {
            if(pce != EMPTY) {
                if(IsBQ(pce) && PieceCol[pce] == side) return TRUE;
                break;
            }
            t_sq += dir;
            pce = pos->pieces[t_sq];
        }
    }

    // 5. KING
    for(index = 0 ; index < 8 ; index++) {
        pce = pos->pieces[sq + KiDir[index]];
        // Note: PieceKing[pce] is a boolean helper, not an index array
        if( pce != OFFBOARD && IsKi(pce) && PieceCol[pce] == side) return TRUE;
    }

    return FALSE;
}