#include "stdio.h"
#include "defs.h"
#include "stdlib.h"

// Macro for generating 64-bit pseudo-random numbers
#define RAND64  ((U64)rand() | \
                 (U64)rand() << 15 | \
                 (U64)rand() << 30 | \
                 (U64)rand() << 45 | \
                 ((U64)rand() & 0xf) << 60 )

// Global Array Definitions (defined once here)
int Sq120toSq64[BRD_SQ_NUM];
int Sq64ToSq120[64];
U64 ClearBit[64];
U64 MakeBit[64];
U64 PieceKeys[13][120];
U64 SideKey;
U64 CasteKeys[16];

// Function to initialize Zobrist keys
void MakeHashKeys() {
    int index = 0;
    int index2 = 0;
    for(index = 0  ; index < 13 ; ++index) {
        for(index2 = 0 ; index2 <120 ; index2++) {
            PieceKeys[index][index2] = RAND64;
        }
    }
    SideKey = RAND64;
    for(int index = 0 ; index <16 ; index++) {
        CasteKeys[index] = RAND64;
    }
}

// Function to create bit masks
void MakeBitsFunc() {
    int index = 0;
    for(index = 0 ; index <64 ; index++) {
        ClearBit[index] = 0ULL;
        MakeBit[index] = 0ULL;
    }
    for(index = 0;index<64;index++) {
        MakeBit[index] = (1ULL << index);
        ClearBit[index] = ~MakeBit[index];
    }
}

// Function to initialize 120-to-64 square mapping
void InitSq120to64() {
    int index = 0;
    int file = FILE_A;
    int rank = RANK1;
    int sq = A1;
    int sq64 = 0;
    for(index = 0 ; index < BRD_SQ_NUM ; ++index) {
        Sq120toSq64[index] = 65;
    }
    for(index = 0; index <64 ; ++index) {   
        Sq64ToSq120[index] = 120;
    }
    for(rank = RANK1; rank<=RANK8 ; ++rank) {
        for(file = FILE_A ; file <=FILE_H ; ++file) {
            sq = FR2SQ(file,rank);
            Sq64ToSq120[sq64] = sq;
            Sq120toSq64[sq] = sq64;
            sq64++;
        }
    }
}

// Main Initialization Routine
void AllInit() {
    // Note: You must ensure RankandFileFunc() and other helpers exist in your source files.
    InitSq120to64();
    MakeBitsFunc();
    MakeHashKeys();
    // RankandFileFunc(); 

    // CRITICAL: Initialize Transposition Table Memory
    InitHashTable(HashTable); 
}