#ifndef DEFS_H
#define DEFS_H
#include "stdlib.h"

#define DEBUG 
#ifndef DEBUG
#define ASSERT(n)
#else
#define ASSERT(n)\
if(!(n)){ \
    printf("%s - Failed" , #n);\
    printf("on %s" , __DATE__);\
    printf("At %s" , __TIME__);\
    printf("In File %s" , __FILE__);\
    printf("At Line %d" , __LINE__);\
    exit(1);}
#endif

typedef unsigned long long U64;
#define BRD_SQ_NUM 120
#define NO_MOVE 0
#define INF 30000
#define MATE 29000
#define MAXMOVES 2048
#define MAXPOSITIONSMOVES 256

typedef struct {
    int move;
    int score;
} S_MOVE;

typedef struct 
{
    S_MOVE moves[MAXPOSITIONSMOVES];
    int count;
}S_MOVELIST;

typedef struct
{
    int move;
    int CastlePerm;
    int enPas;
    int fiftyMove;
    U64 posKey;
}S_Undo;

typedef struct 
{
    int pieces[BRD_SQ_NUM];
    U64 Pawns[3];
    int piecelist[13][10];
    int CastlePerm;
    int KingSq[3];
    int side;
    int enPas;
    int fiftymove;
    int ply;
    int hisply;
    U64 poskey;
    int pceNum[13];
    int bigPce[2];
    int majPce[2];
    int minPce[2];
    int material[2];
    S_Undo history[MAXMOVES];
}Board_Struc;

/* --- TRANSPOSITION TABLE (TT) --- */
#define HFALPHA 1
#define HFBETA  2
#define HFEXACT 3

typedef struct {
    U64 posKey;
    int move;
    int score;
    int depth;
    int flags;
} S_HASHENTRY;

typedef struct {
    S_HASHENTRY *pTable;
    int numEntries;
} S_HASHTABLE;

extern S_HASHTABLE HashTable[1];
extern void InitHashTable(S_HASHTABLE *table);
extern void ClearHashTable(S_HASHTABLE *table);
extern void StoreHashEntry(Board_Struc *pos, int move, int score, int flags, int depth);
extern int ProbeHashEntry(Board_Struc *pos, int *move, int *score, int alpha, int beta, int depth);

/* Move Formats defs */
#define FROMSQ(m) ((m) & 0x7F)
#define TOSQ(m) (((m) >> 7) & 0x7F)
#define CAPTURED(m) (((m) >> 14) & 0xF)
#define PROMOTED(m) (((m) >> 20) & 0xF)

#define MFLAGEP 0x40000
#define MFLAGPS 0x80000
#define MFLAGCA 0x1000000
#define MFLAGCAP 0x7C000
#define MFLAGPROM 0xF00000

/* Constants */
#define NAME "AutoChess V1"
enum { EMPTY, wP, wN, wB, wR, wQ, wK, bP, bN, bB, bR, bQ, bK };
enum { FILE_A , FILE_B , FILE_C , FILE_D , FILE_E ,FILE_F,FILE_G,FILE_H,FILE_NONE };
enum { RANK1 , RANK2 , RANK3 , RANK4 , RANK5 , RANK6 , RANK7,RANK8, RANKN };
enum { WHITE , BLACK , BOTH };
enum { A1 = 21 , B1,C1,D1,E1,F1,G1,H1, A2 = 31 , B2,C2,D2,E2,F2,G2,H2, A3 = 41 , B3,C3,D3,E3,F3,G3,H3, A4 = 51 , B4,C4,D4,E4,F4,G4,H4, A5 = 61 , B5,C5,D5,E5,F5,G5,H5, A6 = 71 , B6,C6,D6,E6,F6,G6,H6, A7 = 81 , B7,C7,D7,E7,F7,G7,H7, A8 = 91 , B8,C8,D8,E8,F8,G8,H8,NO_SQ,OFFBOARD };
enum { FALSE,TRUE };
enum { WKC = 1, WQC = 2, BKC = 4, BQC = 8 };

/* Macros */
#define FR2SQ(f,r) ( (21 + (f)) + ((r)*10) )
#define SQ64(sq120) (Sq120toSq64[(sq120)])
#define SQ120(sq64) (Sq64ToSq120[(sq64)])
#define POP(b) PopBit(b)
#define CNT(b) CountBit(b)
#define CLRBIT(bb,sq) ((bb) &= ClearBit[(sq)])
#define MKBIT(bb,sq) ((bb) |= MakeBit[(sq)])
#define START_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

/* Globals */
extern int Sq120toSq64[BRD_SQ_NUM];
extern int Sq64ToSq120[64];
extern U64 PieceKeys[13][120];
extern U64 SideKey;
extern U64 CasteKeys[16];
extern U64 ClearBit[64];
extern U64 MakeBit[64];
extern int PieceCol[13];
extern int PieceVal[13];
extern int PieceKing[13];
extern int PieceBig[13];
extern int PieceMaj[13];
extern int PieceMin[13];
extern char PceChar[];
extern int FileBrd[120];
extern int RankBrd[120];
extern int PiecePawn[13]; // CRITICAL FIX: Missing extern

extern int IsRQ(int p);
extern int IsBQ(int p);
extern int IsKn(int p);
extern int IsKi(int p);

/* Functions */
extern void AllInit();
extern int fenfunc(char *fen, Board_Struc *pos);
extern void GenerateAllMoves(Board_Struc *pos, S_MOVELIST *list);
extern int MakeMove(Board_Struc *pos, int move);
extern void TakeMove(Board_Struc *pos);
extern int EvalPosition(const Board_Struc *pos);
extern void SearchPosition(Board_Struc *pos, int depth);
extern int SqAttacked(const int sq, const int side, const Board_Struc *pos);
extern int CheckBoard(Board_Struc *pos);
extern U64 InitGetHashKey(Board_Struc *pos);
extern char *PrMove(const int move);
extern int IsRepetition(const Board_Struc *pos);
extern int PopBit(U64 *bB);
extern int CountBit(U64 b);
extern int PieceValid(const int p);
extern int SqOnBoard(const int sq);
extern int ParseMove(char *ptrChar, Board_Struc *pos);
extern void Uci_Loop(Board_Struc *pos, S_HASHTABLE *table);
extern int sideValid(const int side); // CRITICAL FIX: Missing prototype
#endif