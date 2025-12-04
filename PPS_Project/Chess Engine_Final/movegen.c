#include "stdio.h"
#include "defs.h"

#define MOVE(f,t,ca,pro,fl) ( (f) | ((t) << 7) | ( (ca) << 14 ) | ( (pro) << 20 ) | (fl))
#define SQOFFBOARD(sq) (FileBrd[(sq)]==OFFBOARD)

static void AddQuietMove(Board_Struc *pos, int move, S_MOVELIST *list) {
    list->moves[list->count].move = move;
    list->moves[list->count].score = 0;
    list->count++;
}

static void AddCaptureMove(Board_Struc *pos, int move, S_MOVELIST *list) {
    list->moves[list->count].move = move;
    list->moves[list->count].score = 0;
    list->count++;
}

static void AddEnPasMove(Board_Struc *pos, int move, S_MOVELIST *list) {
    list->moves[list->count].move = move;
    list->moves[list->count].score = 0;
    list->count++;
}

static void WhitePawnCapture(Board_Struc *pos, int from, int to, int cap, S_MOVELIST *list) {
    ASSERT(SqOnBoard(from));
    ASSERT(SqOnBoard(to));
    if(PieceKing[cap]) return; 
    
    if(RankBrd[from] == RANK7) {
        AddCaptureMove(pos, MOVE(from,to,cap,wQ,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,wR,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,wB,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,wN,0), list);
    } else {
        AddCaptureMove(pos, MOVE(from,to,cap,EMPTY,0), list);
    }
}

static void WhitePawnEmptyMove(Board_Struc *pos, const int from, const int to, S_MOVELIST *list) {
    ASSERT(SqOnBoard(from));
    ASSERT(SqOnBoard(to));
    if(RankBrd[from] == RANK7) {
        AddQuietMove(pos, MOVE(from,to,EMPTY,wQ,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,wR,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,wB,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,wN,0), list);
    } else {
        AddQuietMove(pos, MOVE(from,to,EMPTY,EMPTY,0), list);
    }
}

static void AddBlackPawnCapMove(Board_Struc *pos, const int from, const int to, const int cap, S_MOVELIST *list) {
    ASSERT(SqOnBoard(from));
    ASSERT(SqOnBoard(to));
    if(PieceKing[cap]) return; 

    if(RankBrd[from] == RANK2) {
        AddCaptureMove(pos, MOVE(from,to,cap,bQ,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,bR,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,bB,0), list);
        AddCaptureMove(pos, MOVE(from,to,cap,bN,0), list);
    } else {
        AddCaptureMove(pos, MOVE(from,to,cap,EMPTY,0), list);
    }
}

static void AddBlackPawnMove(Board_Struc *pos, int from, int to, S_MOVELIST *list) {
    ASSERT(SqOnBoard(from));
    ASSERT(SqOnBoard(to));
    if(RankBrd[from] == RANK2) {
        AddQuietMove(pos, MOVE(from,to,EMPTY,bQ,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,bR,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,bB,0), list);
        AddQuietMove(pos, MOVE(from,to,EMPTY,bN,0), list);
    } else {
        AddQuietMove(pos, MOVE(from,to,EMPTY,EMPTY,0), list);
    }
}

void GenerateAllMoves(Board_Struc *pos, S_MOVELIST *list) {
    list->count = 0;
    int pce = EMPTY;
    int side = pos->side;
    int sq = 0;
    int t_sq = 0;
    int pceNum = 0;
    int dir = 0;
    int index = 0;

    /* WHITE PIECES */
    if(side == WHITE) {
        for(pceNum = 0; pceNum < pos->pceNum[wP]; ++pceNum) {
            sq = pos->piecelist[wP][pceNum];
            ASSERT(SqOnBoard(sq));
            if(pos->pieces[sq] != wP) continue; 

            if(pos->pieces[sq + 10] == EMPTY) {
                WhitePawnEmptyMove(pos, sq, sq + 10, list);
                if(RankBrd[sq] == RANK2 && pos->pieces[sq + 20] == EMPTY) {
                    AddQuietMove(pos, MOVE(sq, (sq + 20), EMPTY, EMPTY, MFLAGPS), list);
                }
            }

            if(!SQOFFBOARD(sq + 9) && PieceCol[pos->pieces[sq + 9]] == BLACK) {
                WhitePawnCapture(pos, sq, sq + 9, pos->pieces[sq + 9], list);
            }
            if(!SQOFFBOARD(sq + 11) && PieceCol[pos->pieces[sq + 11]] == BLACK) {
                WhitePawnCapture(pos, sq, sq + 11, pos->pieces[sq + 11], list);
            }

            if(pos->enPas != NO_SQ) {
                if(sq + 9 == pos->enPas) {
                    AddEnPasMove(pos, MOVE(sq, sq + 9, EMPTY, EMPTY, MFLAGEP), list);
                }
                if(sq + 11 == pos->enPas) {
                    AddEnPasMove(pos, MOVE(sq, sq + 11, EMPTY, EMPTY, MFLAGEP), list);
                }
            }
        }
        
        if(pos->CastlePerm & WKC) {
            if(pos->pieces[F1] == EMPTY && pos->pieces[G1] == EMPTY) {
                if(!SqAttacked(E1, BLACK, pos) && !SqAttacked(F1, BLACK, pos)) {
                    AddQuietMove(pos, MOVE(E1, G1, EMPTY, EMPTY, MFLAGCA), list);
                }
            }
        }
        if(pos->CastlePerm & WQC) {
            if(pos->pieces[D1] == EMPTY && pos->pieces[C1] == EMPTY && pos->pieces[B1] == EMPTY) {
                if(!SqAttacked(E1, BLACK, pos) && !SqAttacked(D1, BLACK, pos)) {
                    AddQuietMove(pos, MOVE(E1, C1, EMPTY, EMPTY, MFLAGCA), list);
                }
            }
        }

    /* BLACK PIECES */
    } else {
        for(pceNum = 0; pceNum < pos->pceNum[bP]; ++pceNum) {
            sq = pos->piecelist[bP][pceNum];
            ASSERT(SqOnBoard(sq));
            if(pos->pieces[sq] != bP) continue;

            if(pos->pieces[sq - 10] == EMPTY) {
                AddBlackPawnMove(pos, sq, sq - 10, list);
                if(RankBrd[sq] == RANK7 && pos->pieces[sq - 20] == EMPTY) {
                    AddQuietMove(pos, MOVE(sq, (sq - 20), EMPTY, EMPTY, MFLAGPS), list);
                }
            }

            if(!SQOFFBOARD(sq - 9) && PieceCol[pos->pieces[sq - 9]] == WHITE) {
                AddBlackPawnCapMove(pos, sq, sq - 9, pos->pieces[sq - 9], list);
            }
            if(!SQOFFBOARD(sq - 11) && PieceCol[pos->pieces[sq - 11]] == WHITE) {
                AddBlackPawnCapMove(pos, sq, sq - 11, pos->pieces[sq - 11], list);
            }
            if(pos->enPas != NO_SQ) {
                if(sq - 9 == pos->enPas) {
                    AddEnPasMove(pos, MOVE(sq, sq - 9, EMPTY, EMPTY, MFLAGEP), list);
                }
                if(sq - 11 == pos->enPas) {
                    AddEnPasMove(pos, MOVE(sq, sq - 11, EMPTY, EMPTY, MFLAGEP), list);
                }
            }
        }
        
        if(pos->CastlePerm & BKC) {
            if(pos->pieces[F8] == EMPTY && pos->pieces[G8] == EMPTY) {
                if(!SqAttacked(E8, WHITE, pos) && !SqAttacked(F8, WHITE, pos)) {
                    AddQuietMove(pos, MOVE(E8, G8, EMPTY, EMPTY, MFLAGCA), list);
                }
            }
        }
        if(pos->CastlePerm & BQC) {
            if(pos->pieces[D8] == EMPTY && pos->pieces[C8] == EMPTY && pos->pieces[B8] == EMPTY) {
                if(!SqAttacked(E8, WHITE, pos) && !SqAttacked(D8, WHITE, pos)) {
                    AddQuietMove(pos, MOVE(E8, C8, EMPTY, EMPTY, MFLAGCA), list);
                }
            }
        }
    }

    /* SLIDERS & NON-SLIDERS */
    int Sliders[] = { (side==WHITE?wN:bN), (side==WHITE?wK:bK), (side==WHITE?wB:bB), (side==WHITE?wR:bR), (side==WHITE?wQ:bQ) };
    
    for(int i = 0; i < 5; ++i) {
        pce = Sliders[i];
        for(pceNum = 0; pceNum < pos->pceNum[pce]; ++pceNum) {
            sq = pos->piecelist[pce][pceNum];
            
            /* SAFETY FILTER: If board doesn't match list, skip (Ghost) */
            if(pos->pieces[sq] != pce) continue;

            if(IsKn(pce) || IsKi(pce)) {
                /* Non-Sliding (Knights & Kings) */
                int KnDir[8] = { -8, -19, -21, -12, 8, 19, 21, 12};
                int KiDir[8] = { -1, -10, 1, 10, -9, -11, 11, 9 };
                int *DirArray = IsKn(pce) ? KnDir : KiDir;
                
                for(index = 0; index < 8; ++index) {
                    t_sq = sq + DirArray[index];
                    if(SQOFFBOARD(t_sq)) continue;
                    
                    if(pos->pieces[t_sq] != EMPTY) {
                        if(PieceCol[pos->pieces[t_sq]] != side) {
                            if(PieceKing[pos->pieces[t_sq]]) continue; 
                            AddCaptureMove(pos, MOVE(sq, t_sq, pos->pieces[t_sq], EMPTY, 0), list);
                        }
                    } else {
                        AddQuietMove(pos, MOVE(sq, t_sq, EMPTY, EMPTY, 0), list);
                    }
                }
            } else {
                /* Sliding (Bishops, Rooks, Queens) */
                int startDir = (IsBQ(pce) && !IsRQ(pce)) ? 4 : 0; 
                int endDir = (IsRQ(pce) && !IsBQ(pce)) ? 4 : 8;   
                int RkDir[4] = { -1, -10, 1, 10 };
                int BiDir[4] = { -9, -11, 11, 9 };
                
                for(int d = startDir; d < endDir; ++d) {
                    dir = (d < 4) ? RkDir[d] : BiDir[d-4];
                    t_sq = sq + dir;
                    
                    while(!SQOFFBOARD(t_sq)) {
                        if(pos->pieces[t_sq] != EMPTY) {
                            if(PieceCol[pos->pieces[t_sq]] != side) {
                                if(PieceKing[pos->pieces[t_sq]]) break; 
                                AddCaptureMove(pos, MOVE(sq, t_sq, pos->pieces[t_sq], EMPTY, 0), list);
                            }
                            break;
                        }
                        AddQuietMove(pos, MOVE(sq, t_sq, EMPTY, EMPTY, 0), list);
                        t_sq += dir;
                    }
                }
            }
        }
    }
}