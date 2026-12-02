#ifndef KNIGHT_GRAPH_H
#define KNIGHT_GRAPH_H

#include <vector>

using namespace std;

// An n x n chessboard modeled as an undirected graph.
// node# = row * side length + col. (This is nifty that I did not think of on my own)
// An edge connects two nodes when the knight can reach it (legal move)
// Stored as an adjacency list. legal_moves_by_node[node] holds every node reachable from node in one move.
class KnightGraph {
public:
    KnightGraph();

    // learned that explicit can save a lot of heartburn
    explicit KnightGraph(int length); // makes length x length grid

    int boardSize(); // side length
    int total_nodes_count(); // total squares

    // get node number based on its (row, col) location
    int node_number(int row, int col);

    int get_row(int node);
    int get_col(int node);
    bool in_bounds(int row, int col);

    // Every node the knight can reach from current node.
    vector<int> legal_moves(int node);

private:
    int side_length;

    // One vector of legal moves per node.
    vector<vector<int>> legal_moves_by_node;

    void find_legal_moves();
};

#endif
