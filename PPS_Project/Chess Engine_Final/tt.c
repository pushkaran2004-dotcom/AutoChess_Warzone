#include "stdio.h"
#include "defs.h"
#include "stdlib.h"

S_HASHTABLE HashTable[1];

void InitHashTable(S_HASHTABLE *table) {
    // 1MB entries for testing (approx 24MB)
    table->numEntries = 0x100000; 
    table->pTable = (S_HASHENTRY *) malloc(table->numEntries * sizeof(S_HASHENTRY));
    if(table->pTable == NULL) {
        printf("Hash Allocation Failed, trying smaller...\n");
        table->numEntries = 0x10000; /* Fallback size */
        table->pTable = (S_HASHENTRY *) malloc(table->numEntries * sizeof(S_HASHENTRY));
    }
    ClearHashTable(table);
}

void ClearHashTable(S_HASHTABLE *table) {
    for(S_HASHENTRY *tableEntry = table->pTable; tableEntry < table->pTable + table->numEntries; tableEntry++) {
        tableEntry->posKey = 0ULL;
        tableEntry->move = NO_MOVE;
        tableEntry->depth = 0;
        tableEntry->score = 0;
        tableEntry->flags = 0;
    }
}

void StoreHashEntry(Board_Struc *pos, int move, int score, int flags, int depth) {
    // Use the Zobrist key modulo table size for the index
    int index = pos->poskey % HashTable->numEntries;
    
    // Simple replacement: Overwrite if new depth is better or slot is empty
    if (HashTable->pTable[index].depth <= depth || HashTable->pTable[index].posKey == 0ULL) {
        HashTable->pTable[index].posKey = pos->poskey;
        HashTable->pTable[index].move = move;
        HashTable->pTable[index].score = score;
        HashTable->pTable[index].flags = flags;
        HashTable->pTable[index].depth = depth;
    }
}

int ProbeHashEntry(Board_Struc *pos, int *move, int *score, int alpha, int beta, int depth) {
    int index = pos->poskey % HashTable->numEntries;
    
    // Check for position match (collision possible, so check key)
    if(HashTable->pTable[index].posKey == pos->poskey) {
        *move = HashTable->pTable[index].move;
        
        // If stored depth is sufficient, check for cutoffs
        if(HashTable->pTable[index].depth >= depth) {
            *score = HashTable->pTable[index].score;
            
            // Check flags for cutoff type
            switch(HashTable->pTable[index].flags) {
                case HFALPHA: if(*score <= alpha) { *score=alpha; return TRUE; } break;
                case HFBETA:  if(*score >= beta)  { *score=beta;  return TRUE; } break;
                case HFEXACT: return TRUE; break;
            }
        }
    }
    return FALSE;
}