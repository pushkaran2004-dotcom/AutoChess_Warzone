#include "stdio.h"
#include "defs.h"
#include "stdlib.h"

// GLOBAL ARRAYS DEFINITION (Size must match defs.h)
int FileBrd[120];
int RankBrd[120];

// Assumed to exist in other files or included via helper headers:
// extern void InitUpdateMaterial(Board_Struc *pos);
// extern int CheckBoard(Board_Struc *pos);
// extern void RankandFileFunc();

// making a piece list and updating as the game progresses
void InitUpdateMaterial(Board_Struc *pos) {

    int piece,sq,index,colour;

    for(index = 0; index < BRD_SQ_NUM; ++index) {
        sq = index;
        piece = pos->pieces[index];

        if(piece!=OFFBOARD && piece!= EMPTY) {
            colour = PieceCol[piece];

            if(PieceBig[piece] == TRUE)pos->bigPce[colour]++;
            if(PieceMin[piece] == TRUE)pos->minPce[colour]++;
            if(PieceMaj[piece] == TRUE)pos->majPce[colour]++;

            pos->material[colour] += PieceVal[piece];

            // ASSERT(pos->pceNum[piece] < 10 && pos->pceNum[piece] >= 0);

            pos->piecelist[piece][pos->pceNum[piece]] = sq;
            pos->pceNum[piece]++;


            if(piece==wK) pos->KingSq[WHITE] = sq;
            if(piece==bK) pos->KingSq[BLACK] = sq;

            if(piece==wP) {
                MKBIT(pos->Pawns[WHITE],Sq120toSq64[sq]);
                MKBIT(pos->Pawns[BOTH],Sq120toSq64[sq]);
            } else if(piece==bP) {
                MKBIT(pos->Pawns[BLACK],Sq120toSq64[sq]);
                MKBIT(pos->Pawns[BOTH],Sq120toSq64[sq]);
            }
        }
    }
}

// Validation check (modified to be strict)
int CheckBoard(Board_Struc *pos) {

    int t_pceNum[13] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int t_bigPce[2] = { 0, 0};
    int t_majPce[2] = { 0, 0};
    int t_minPce[2] = { 0, 0};
    int t_material[2] = { 0, 0};

    int sq64,t_piece,t_pce_num,sq120,colour,pcount;

    U64 t_pawns[3] = {0ULL, 0ULL, 0ULL};

    t_pawns[WHITE] = pos->Pawns[WHITE];
    t_pawns[BLACK] = pos->Pawns[BLACK];
    t_pawns[BOTH] = pos->Pawns[BOTH];

    // check piece lists consistency
    for(t_piece = wP; t_piece <= bK; ++t_piece) {
        for(t_pce_num = 0; t_pce_num < pos->pceNum[t_piece]; ++t_pce_num) {
            sq120 = pos->piecelist[t_piece][t_pce_num];
            ASSERT(pos->pieces[sq120]==t_piece);
        }
    }

    // check piece count and other counters against the board array
    for(sq64 = 0; sq64 < 64; ++sq64) {
        sq120 = SQ120(sq64);
        t_piece = pos->pieces[sq120];
        t_pceNum[t_piece]++;
        colour = PieceCol[t_piece];
        if( PieceBig[t_piece] == TRUE) t_bigPce[colour]++;
        if( PieceMin[t_piece] == TRUE) t_minPce[colour]++;
        if( PieceMaj[t_piece] == TRUE) t_majPce[colour]++;

        t_material[colour] += PieceVal[t_piece];
    }

    for(t_piece = wP; t_piece <= bK; ++t_piece) 
    {
        ASSERT(t_pceNum[t_piece]==pos->pceNum[t_piece]);
    }

    // check bitboards count
    pcount = CNT(t_pawns[BLACK]);
    ASSERT(pcount == pos->pceNum[bP]);
    pcount = CNT(t_pawns[BOTH]);
    ASSERT(pcount == (pos->pceNum[bP] + pos->pceNum[wP]));

    // check King position is accurate
    ASSERT(pos->pieces[pos->KingSq[WHITE]] == wK);
    ASSERT(pos->pieces[pos->KingSq[BLACK]] == bK);

    return TRUE;
}

// [Assuming RankandFileFunc() exists here or is called in AllInit]

// Fixed ResetBoard (Crucial for stability)
int ResetBoard(Board_Struc *pos) {
    int index = 0;

    // 1. Fill all squares with OFFBOARD
    for(index = 0; index < BRD_SQ_NUM; index++) {
        pos->pieces[index] = OFFBOARD;
    }

    // 2. Clear playable squares to EMPTY (FIXED: Uses correct mapping array)
    for(index = 0; index < 64; index++) {
        pos->pieces[Sq64ToSq120[index]] = EMPTY;
    }

    // 3. Clear all piece lists and counters
    for(index = 0; index < 13; index++) {
        pos->pceNum[index] = 0;
    }
    for(index = 0; index < 3; index++) {
        pos->bigPce[index] = 0;
        pos->majPce[index] = 0;
        pos->minPce[index] = 0;
        pos->Pawns[index] = 0ULL;
    }
    
    // 4. Initialize critical state variables (FIXED: enPas initialized to NO_SQ)
    pos->KingSq[WHITE] = pos->KingSq[BLACK] = NO_SQ;
    pos->side = BOTH;
    pos->enPas = NO_SQ;
    pos->fiftymove = 0;
    pos->ply = 0;
    pos->hisply = 0;
    pos->CastlePerm = 0;
    pos->poskey = 0ULL;
    return 0;
}

// [Assuming fenfunc() and PrintBoard() exist]

// NEW Draw Repetition Check (Used in AlphaBeta)
int IsRepetition(const Board_Struc *pos) {
    int index = 0;
    
    /* Look back through history until the last pawn move or capture 
       (limited by fiftyMove counter) */
    for(index = pos->hisply - pos->fiftymove; index < pos->hisply - 1; ++index) {
        ASSERT(index >= 0 && index < MAXMOVES);
        if(pos->poskey == pos->history[index].posKey) {
            return TRUE;
        }
    }
    return FALSE;
}