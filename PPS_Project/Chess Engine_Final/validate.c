#include "defs.h"

int SqOnBoard(const int sq)
{
    // Checks if the file/rank of the square is OFFBOARD
    return (FileBrd[sq] == OFFBOARD) ? 0 : 1;
}

int sideValid(const int side)
{
    // Checks if side is WHITE or BLACK
    return (side == WHITE || side == BLACK) ? 1 : 0;
}

int PieceRankValid(const int fr)
{
    // Checks if file/rank value is between 0 and 7
    return (fr >= 0 && fr <= 7) ? 1 : 0;
}

int PieceValidEmpty(const int pce) {
    // Checks if piece is EMPTY or any valid piece type
    return (pce >= EMPTY && pce <= bK) ? 1 : 0;
}

int PieceValid(const int p)
{
    // CRITICAL CHECK: Checks if piece is a valid, active piece (not EMPTY or OFFBOARD)
    // Fixed the off-by-one error (p <= bK)
    return (p >= wP && p <= bK)? 1:0;
}