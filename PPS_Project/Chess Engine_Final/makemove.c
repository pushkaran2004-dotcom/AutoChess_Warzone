#include "stdio.h"
#include "defs.h"

#define HASH_PCE(pce,sq) (pos->poskey ^= (PieceKeys[(pce)][(sq)]))
#define HASH_CA (pos->poskey ^= (CasteKeys[(pos->CastlePerm)]))
#define HASH_SIDE (pos->poskey ^= (SideKey))
#define HASH_EP (pos->poskey ^= (PieceKeys[EMPTY][(pos->enPas)]))

static const int CastlePerm[120] = {
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 13, 15, 15, 15, 12, 15, 15, 14, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15,  7, 15, 15, 15,  3, 15, 15, 11, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15
};

static void ClearPiece(const int sq, Board_Struc *pos) {
    ASSERT(SqOnBoard(sq));
    int pce = pos->pieces[sq];
    
    if (pce == EMPTY) return; 

    ASSERT(PieceValid(pce));
    int col = PieceCol[pce];
    int index = 0;
    int t_pceNum = -1;
    
    HASH_PCE(pce, sq);
    pos->pieces[sq] = EMPTY;
    pos->material[col] -= PieceVal[pce];
    
    if(PieceBig[pce]) {
        pos->bigPce[col]--;
        if(PieceMaj[pce]) pos->majPce[col]--;
        else pos->minPce[col]--;
    } else {
        CLRBIT(pos->Pawns[col], Sq120toSq64[sq]);
        CLRBIT(pos->Pawns[BOTH], Sq120toSq64[sq]);
    }
    
    for(index = 0; index < pos->pceNum[pce]; ++index) {
        if(pos->piecelist[pce][index] == sq) {
            t_pceNum = index;
            break;
        }
    }
    
    if(t_pceNum != -1) {
        pos->pceNum[pce]--;
        pos->piecelist[pce][t_pceNum] = pos->piecelist[pce][pos->pceNum[pce]];
    }
}

static void AddPiece(const int sq, Board_Struc *pos, const int pce) {
    ASSERT(PieceValid(pce));
    ASSERT(SqOnBoard(sq));
    int col = PieceCol[pce];
    
    HASH_PCE(pce, sq);
    pos->pieces[sq] = pce;
    
    if(PieceBig[pce]) {
        pos->bigPce[col]++;
        if(PieceMaj[pce]) pos->majPce[col]++;
        else pos->minPce[col]++;
    } else {
        MKBIT(pos->Pawns[col], Sq120toSq64[sq]);
        MKBIT(pos->Pawns[BOTH], Sq120toSq64[sq]);
    }
    
    pos->material[col] += PieceVal[pce];
    if(pos->pceNum[pce] < 10) {
        pos->piecelist[pce][pos->pceNum[pce]++] = sq;
    }
}

static void MovePiece(const int from, const int to, Board_Struc *pos) {
    ASSERT(SqOnBoard(from));
    ASSERT(SqOnBoard(to));
    int index = 0;
    int pce = pos->pieces[from];
    int col = PieceCol[pce];
    
    HASH_PCE(pce, from);
    pos->pieces[from] = EMPTY;
    
    HASH_PCE(pce, to);
    pos->pieces[to] = pce;
    
    if(!PieceBig[pce]) {
        CLRBIT(pos->Pawns[col], Sq120toSq64[from]);
        CLRBIT(pos->Pawns[BOTH], Sq120toSq64[from]);
        MKBIT(pos->Pawns[col], Sq120toSq64[to]);
        MKBIT(pos->Pawns[BOTH], Sq120toSq64[to]);
    }
    
    if(PieceKing[pce]) {
        pos->KingSq[col] = to;
    }

    int found = 0;
    for(index = 0; index < pos->pceNum[pce]; ++index) {
        if(pos->piecelist[pce][index] == from) {
            pos->piecelist[pce][index] = to;
            found = 1;
            break;
        }
    }
    ASSERT(found);
}

int MakeMove(Board_Struc *pos, int move) {
    ASSERT(CheckBoard(pos));
    int from = FROMSQ(move);
    int to = TOSQ(move);
    int side = pos->side;
    
    if(!SqOnBoard(from) || pos->pieces[from] == EMPTY) return FALSE;

    pos->history[pos->hisply].posKey = pos->poskey;
    
    if(move & MFLAGEP) {
        if(side == WHITE) ClearPiece(to - 10, pos);
        else ClearPiece(to + 10, pos);
    } else if (move & MFLAGCA) {
        switch(to) {
            case C1: MovePiece(A1, D1, pos); break;
            case C8: MovePiece(A8, D8, pos); break;
            case G1: MovePiece(H1, F1, pos); break;
            case G8: MovePiece(H8, F8, pos); break;
            default: ASSERT(FALSE); break;
        }
    }
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->history[pos->hisply].move = move;
    pos->history[pos->hisply].fiftyMove = pos->fiftymove;
    pos->history[pos->hisply].enPas = pos->enPas;
    pos->history[pos->hisply].CastlePerm = pos->CastlePerm;
    
    pos->CastlePerm &= CastlePerm[from];
    pos->CastlePerm &= CastlePerm[to];
    HASH_CA;
    
    pos->fiftymove++;
    pos->hisply++;
    pos->ply++;
    
    if(CAPTURED(move) != EMPTY) {
        ClearPiece(to, pos);
        pos->fiftymove = 0;
    }
    
    if(PiecePawn[pos->pieces[from]]) {
        pos->fiftymove = 0;
        if(move & MFLAGPS) {
            if(side == WHITE) {
                pos->enPas = from + 10;
                ASSERT(RankBrd[pos->enPas] == RANK3);
            } else {
                pos->enPas = from - 10;
                ASSERT(RankBrd[pos->enPas] == RANK6);
            }
            HASH_EP;
        }
    } else {
        pos->enPas = NO_SQ;
    }
    
    MovePiece(from, to, pos);
    
    if(PROMOTED(move) != EMPTY) {
        ClearPiece(to, pos);
        AddPiece(to, pos, PROMOTED(move));
    }
    
    pos->side ^= 1;
    HASH_SIDE;
    
    ASSERT(CheckBoard(pos));
    
    if(SqAttacked(pos->KingSq[side], pos->side, pos)) {
        TakeMove(pos);
        return FALSE;
    }
    
    return TRUE;
}

void TakeMove(Board_Struc *pos) {
    ASSERT(CheckBoard(pos));
    pos->hisply--;
    pos->ply--;
    
    int move = pos->history[pos->hisply].move;
    int from = FROMSQ(move);
    int to = TOSQ(move);
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->CastlePerm = pos->history[pos->hisply].CastlePerm;
    pos->fiftymove = pos->history[pos->hisply].fiftyMove;
    pos->enPas = pos->history[pos->hisply].enPas;
    
    if(pos->enPas != NO_SQ) HASH_EP;
    HASH_CA;
    
    pos->side ^= 1;
    HASH_SIDE;
    
    if(MFLAGEP & move) {
        if(pos->side == WHITE) AddPiece(to - 10, pos, bP);
        else AddPiece(to + 10, pos, wP);
    } else if(MFLAGCA & move) {
        switch(to) {
            case C1: MovePiece(D1, A1, pos); break;
            case C8: MovePiece(D8, A8, pos); break;
            case G1: MovePiece(F1, H1, pos); break;
            case G8: MovePiece(F8, H8, pos); break;
            default: ASSERT(FALSE); break;
        }
    }
    
    MovePiece(to, from, pos);
    
    if(CAPTURED(move) != EMPTY) {
        AddPiece(to, pos, CAPTURED(move));
    }
    
    if(PROMOTED(move) != EMPTY) {
        ClearPiece(from, pos);
        AddPiece(from, pos, (PieceCol[PROMOTED(move)] == WHITE ? wP : bP));
    }
    
    ASSERT(CheckBoard(pos));
}