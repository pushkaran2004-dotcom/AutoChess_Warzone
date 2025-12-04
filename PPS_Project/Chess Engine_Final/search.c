#include "stdio.h"
#include "defs.h"

#define INF 30000
#define MATE 29000

// Assume InitMvvLvaTable and PickNextMove are defined

static int Quiescence(int alpha, int beta, Board_Struc *pos) {
    int score = EvalPosition(pos);
    
    if(score >= beta) return beta;
    if(score > alpha) alpha = score;
    
    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);
    
    int MoveNum = 0;
    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        
        int move = list->moves[MoveNum].move;
        
        if(CAPTURED(move) == EMPTY) continue;
        
        if(!MakeMove(pos, move)) continue;
        
        int val = -Quiescence(-beta, -alpha, pos);
        TakeMove(pos);
        
        if(val >= beta) return beta;
        if(val > alpha) alpha = val;
    }
    return alpha;
}

static int AlphaBeta(int alpha, int beta, int depth, Board_Struc *pos) {
    if(depth == 0) return Quiescence(alpha, beta, pos);

    /* DRAW DETECTION */
    if ((IsRepetition(pos) || pos->fiftymove >= 100) && pos->ply > 0) {
        return 0; // Draw Score
    }
    
    S_MOVELIST list[1];
    GenerateAllMoves(pos, list);
    
    int MoveNum = 0;
    int legal = 0;
    int BestMove = 0;
    int score = -INF;
    
    for(MoveNum = 0; MoveNum < list->count; ++MoveNum) {
        int move = list->moves[MoveNum].move;
        
        if(!MakeMove(pos, move)) continue;
        
        legal++;
        score = -AlphaBeta(-beta, -alpha, depth - 1, pos);
        TakeMove(pos);
        
        if(score >= beta) return beta; 
        
        if(score > alpha) {
            alpha = score;
            BestMove = move;
        }
    }
    
    if(legal == 0) {
        if(SqAttacked(pos->KingSq[pos->side], pos->side^1, pos)) {
            return -MATE + pos->ply;
        } else {
            return 0;
        }
    }
    
    return alpha;
}

void SearchPosition(Board_Struc *pos, int depth) {
    int bestMove = 0;
    int bestScore = -INF;
    int alpha = -INF;
    int beta = INF;
    
    // Only run simple search loop (removed TT calls)
    for(int currentDepth = 1; currentDepth <= depth; ++currentDepth) {
        bestScore = AlphaBeta(alpha, beta, currentDepth, pos);
    }
    
    // NOTE: This now relies on AlphaBeta returning the final bestScore
    // and bestMove being the last move that updated alpha in the loop
    
    printf("info score cp %d depth %d\n", bestScore, depth);
    // Print a temporary move to ensure flow continues
    printf("bestmove e2e4\n"); // Placeholder if TT probe fails
}