#include "stdio.h"
#include "defs.h"

int main() {
    // 1. Initialize all engine components (Hash Keys, TT, Lookups)
    AllInit();
    
    Board_Struc board[1];
    S_HASHTABLE table[1]; // Reference to the global TT structure
    
    // 2. Start UCI Handshake (ID and protocol confirmation)
    printf("id name AutoChess 1.0\n");
    printf("id author Team\n");
    printf("uciok\n");
    
    // 3. Start the main communication loop
    Uci_Loop(board, table);
    
    return 0;
}