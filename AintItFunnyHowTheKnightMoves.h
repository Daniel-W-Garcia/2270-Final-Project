#ifndef KNIGHT_TOUR_H
#define KNIGHT_TOUR_H

#include <vector>

#include "KnightGraph.h"

using namespace std;

//Find a route to visit all squares with the knight without revisiting a square
class AintItFunnyHowTheKnightMoves {
public:
    explicit AintItFunnyHowTheKnightMoves(KnightGraph board);

    //can we get through the whole board from a given start location
    bool solve_attempt(int start_node);

    // the route taken in order.
    vector<int> path();

    // Number of times dfs() was called during the last solve_attempt()
    long long callCount();

    // Draws the board as a grid, showing only moves 1 through to_move.
    void printBoard(int to_move, bool show_knight);

    // Redraws one square of a board.
    // moves the cursor to the square of the move number and prints the number or shows the knight
    void drawSquare(int move_number, bool show_knight);

    // unvisited squares reachable from node
    int count_onward_moves(int node);

private:
    KnightGraph graph;
    vector<bool> visited;
    vector<int> tour;// nodes in the order visited so far
    long long calls; //how many times did we call dfs

    //this is the engine of everything. If there's a path, it's usually found in n^2 calls. if there isn't then it can have 2m calls
    bool dfs(int node);

    // Prints one horizontal line of the grid as '+----+----+----+'
    void printGridLine();
};

#endif
