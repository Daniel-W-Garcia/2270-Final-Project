#include "AintItFunnyHowTheKnightMoves.h"

#include <iostream>

using namespace std;

AintItFunnyHowTheKnightMoves::AintItFunnyHowTheKnightMoves(KnightGraph board) {
    graph = board;
    calls = 0;
}

bool AintItFunnyHowTheKnightMoves::solve_attempt(int start_node) {
    //input validation
    if (start_node < 0 || start_node >= graph.total_nodes_count()) {
        cout << "invalid starting node" << endl;
        return false;
    }
    visited.assign(graph.total_nodes_count(), false); // every square starts unvisited
    tour.clear(); //empty vector to start
    calls = 0;

    // Every knight move lands on the opposite color, so a tour goes
    // color A, B, A, B... An odd board has an odd number of squares, so one color has one extra
    // square. A full tour has to start and end on that majority color.
    // Starting on the minority color can never work, so just bail out before it hangs
    int side_length = graph.boardSize();
    int start_row = graph.get_row(start_node);
    int start_col = graph.get_col(start_node);

    //check if starting on a minority color.
    if (side_length % 2 == 1 && (start_row + start_col) % 2 == 1) {
        cout << "No tour possible: odd board and the start square is the minority color" << endl;

        // How many dfs calls the search would burn to prove the same thing by trying every path.
        // Both numbers are rough estimates.
        if (side_length == 5) {
            cout << "Searching would take about 1.7 million dfs calls to prove that" << endl;
        } else if (side_length == 7) {
            cout << "Searching would take roughly 3 quadrillion dfs calls to prove that. So if you wanna let it run for 6-50 years, feel free" << endl;
        }
        return false;
    }

    return dfs(start_node);
}

//order of squares visited
vector<int> AintItFunnyHowTheKnightMoves::path() {
    return tour;
}

// interesting tidbit. long is 8 bytes on Linux but only 4 on Windows. 'long long' is 64bits min everywhere
long long AintItFunnyHowTheKnightMoves::callCount() {
    return calls;
}

//For Warnsdorff this count will be used to decide the next jump. Smallest number wins and so on
int AintItFunnyHowTheKnightMoves::count_onward_moves(int node) {
    int count = 0;
    for (auto move : graph.legal_moves(node)) {
        if (visited[move] == false) {
            count++;
        }
    }
    return count;
}

bool AintItFunnyHowTheKnightMoves::dfs(int node) {
    calls++;
    visited[node] = true;
    tour.push_back(node);

    //every square is visited so this is a successful tour
    int tour_size = tour.size();
    if (tour_size == graph.total_nodes_count()) {
        return true;
    }

    //Collect all legal moves, weed out the visited nodes below.
    vector<int> all_moves = graph.legal_moves(node);

    //Hold possible next jump node numbers. No previously visited nodes should make it into this vector
    vector<int> onward_options;
    for (auto move : all_moves) {
        //only consider unvisited squares as options
        if (visited[move] == false) {
            onward_options.push_back(move);//build the vector of possible moves
        }
    }

    int options_count = onward_options.size();

    //vector to hold which squares we have jumped to and failed
    vector<bool> tried;
    tried.assign(options_count, false); //set all values to false

    // each pass picks the next option with the fewest onward moves (in theory at least)
    for (int attempt = 0; attempt < options_count; attempt++) {
        int least_options = 9; //9 is not a possible number of options for a Knight
        int next_jump = -1;
        for (int i = 0; i < options_count; i++) {
            if (tried[i] == false) {
                int onward_moves_count = count_onward_moves(onward_options[i]);
                if (onward_moves_count < least_options) {
                    least_options = onward_moves_count;
                    next_jump = i;//finding the least amount of possible jumps
                }
            }
        }
        tried[next_jump] = true;
        int next_node = onward_options[next_jump]; // the square to jump to
        bool tour_found = dfs(next_node);// recursive call after we found the next jump
        if (tour_found) {
            return true;
        }
    }

    //If there's just no way through from the square we're working on
    visited[node] = false;
    tour.pop_back();
    return false;
}

//UI drawing individual squares to fake animation
void AintItFunnyHowTheKnightMoves::drawSquare(int move_number, bool show_knight) {
    //the square the knight landed on for this move number
    int node = tour[move_number - 1];

    //first 2 lines are taken by non-data things so line 3 is the first row
    int line = 3 + 2 * graph.get_row(node);

    // each square is 5 characters wide counting its '|' border. The 6 lands us in the middle of the first square
    int column = 6 + 5 * graph.get_col(node);

    // ANSI code that jumps the cursor to that line and column
    // totally did this all by myself and didn't steal it from someone else....
    // I felt like this was fair play since it's not part of the material, so I appropriated an idea from someone else
    cout << "\033[" << line << ";" << column << "H";

    if (show_knight) {
        cout << " ♞"; // cool knight symbol. couldn't figure out how to make it bigger and still line up though
    } else if (move_number < 10) { // add a space for single digits
        cout << " " << move_number;
    } else {
        cout << move_number;
    }
}

void AintItFunnyHowTheKnightMoves::printGridLine() {
    int num_squares = graph.boardSize();
    cout << "   ";
    for (int c = 0; c < num_squares; c++) {
        cout << "+----";
    }
    cout << "+" << endl;
}

//printing the board as we go
void AintItFunnyHowTheKnightMoves::printBoard(int to_move, bool show_knight) {
    int side_length = graph.boardSize();
    int tour_size = tour.size();

    vector<int> move_number;
    move_number.assign(graph.total_nodes_count(), 0);// all 0's to start
    for (int i = 0; i < tour_size; i++) {
        move_number[tour[i]] = i + 1;
    }

    // column numbers across the top
    cout << "   ";
    for (int c = 0; c < side_length; c++) {
        cout << "  " << c << "  ";
    }
    cout << endl;

    for (int row = 0; row < side_length; row++) {
        printGridLine();
        cout << " " << row << " "; // row number down the left side
        for (int col = 0; col < side_length; col++) {
            int square_move_number = move_number[graph.node_number(row, col)];

            // Every square is 4 characters wide so the columns line up.
            if (square_move_number == 0 || square_move_number > to_move) {
                cout << "|    "; // not reached yet
            } else if (square_move_number == to_move && show_knight) {
                cout << "|  ♞ "; // the knight is on the square
            } else if (square_move_number < 10) {
                cout << "|  " << square_move_number << " ";//spacing for single digits
            } else {
                cout << "| " << square_move_number << " ";//spacing for double digits
            }
        }
        cout << "|" << endl;
    }
    printGridLine();
}
