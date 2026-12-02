#include "KnightGraph.h"

using namespace std;

// 8 possible (fewer near an edge. "A knight on the rail is doomed to fail!") 'L' moves: 2 squares one way, 1 square perpendicular.
const int ROW_OFFSETS[8] = {-2, -2, -1, -1, 1, 1, 2, 2}; //over 2 up/down 1 pattern. or up/down 2 over 1
const int COL_OFFSETS[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

//default constructor to solve compile time error I had
KnightGraph::KnightGraph() {
    side_length = 0;
}

//'real' constructor that builds a board based on int passed in param
KnightGraph::KnightGraph(int length) {
    side_length = length;
    legal_moves_by_node.resize(side_length * side_length); // one empty neighbor list per square
    find_legal_moves();
}

//return row (or col) length
int KnightGraph::boardSize() {
    return side_length;
}

//return total number of squares (nodes)
int KnightGraph::total_nodes_count() {
    return side_length * side_length;
}

//return the number of the node in the grid. Starts at 0 in top left, finishes the row then moves down ending in bottom right
int KnightGraph::node_number(int row, int col) {
    return row * side_length + col;
}

int KnightGraph::get_row(int node) {
    return node / side_length;
}

int KnightGraph::get_col(int node) {
    return node % side_length;
}

bool KnightGraph::in_bounds(int row, int col) {
    if (row >= 0 && row < side_length && col >= 0 && col < side_length) {
        return true;
    }
    return false;
}

//return a vector of legal moves from a given node
vector<int> KnightGraph::legal_moves(int node) {
    return legal_moves_by_node[node];
}

void KnightGraph::find_legal_moves() {
    for (int node = 0; node < total_nodes_count(); node++) {
        int r = get_row(node);
        int c = get_col(node);
        for (int i = 0; i < 8; i++) {
            int move_row = r + ROW_OFFSETS[i];
            int move_col = c + COL_OFFSETS[i];
            if (in_bounds(move_row, move_col)) {
                legal_moves_by_node[node].push_back(node_number(move_row, move_col));//convert (row, col) to int
            }
        }
    }
}