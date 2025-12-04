#include "stdio.h"
#include "defs.h"

int main() {
    AllInit();
    
    Board_Struc board[1];
    
    printf("\n=== TEST 1: Back Rank Mate in 1 ===\n");
    // FEN: White Rook at a1, King at e1. Black King at h8, trapped by pawns.
    // Expected: bestmove a1a8 (Mate!)
    fenfunc("7k/6pp/8/8/8/8/8/R3K3 w Q - 0 1", board);
    PrintBoard(board);
    printf("Searching Depth 2...\n");
    SearchPosition(board, 2);
    
    printf("\n=== TEST 2: Smothered Mate in 2 ===\n");
    // FEN: The classic Smothered Mate puzzle setup.
    // Expected: bestmove d5f6 (Nf6+)
    fenfunc("r2qkb1r/pp2nppp/3p4/2pNN1B1/2BnP3/3P4/PPP2PPP/R2bK2R w KQkq - 1 0", board);
    PrintBoard(board);
    printf("Searching Depth 4...\n");
    SearchPosition(board, 4);
    
    return 0;
}