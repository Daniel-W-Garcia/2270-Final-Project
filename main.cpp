#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "KnightGraph.h"
#include "AintItFunnyHowTheKnightMoves.h"

using namespace std;

// Wipes the terminal and puts the cursor back at the top left.
void clearScreen() {
  cout << "\033[2J\033[H";
}

// Jumps the cursor to the correct square in the UI
void moveCursor(int line, int column) {
  cout << "\033[" << line << ";" << column << "H";
}

// interval between writing the new move in milliseconds.
void waitFor(int milliseconds) {
  this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

int main() {
  int size;
  int row;
  int col;

  cout << "Board size (5 to 8): ";
  cin >> size;
  cout << "Start row (0 to " << size - 1 << "): ";
  cin >> row;
  cout << "Start col (0 to " << size - 1 << "): ";
  cin >> col;


  KnightGraph board(size);
  if (board.in_bounds(row, col) == false) {
    cout << "That is not a square that exists on your chosen board." << endl;
    return 0;
  }

  AintItFunnyHowTheKnightMoves solver(board);
  bool found = solver.solve_attempt(board.node_number(row, col));

  if (found) {
    vector<int> tour = solver.path();
    int total_moves = tour.size();

    int speed;
    cout << "Tour found! Replay speed (1 = slow, 2 = medium, 3 = fast, 0 = step with Enter): ";
    cin >> speed;

    // choose how fast the animation prints
    int delay_ms = 0;
    if (speed == 1) {
      delay_ms = 1000;
    } else if (speed == 2) {
      delay_ms = 500;
    } else if (speed == 3) {
      delay_ms = 250;
    }

    string line;
    getline(cin, line); // throw away the key presses left over from typing the speed

    // draw the empty grid
    clearScreen();
    solver.printBoard(0, false);
    int running_info = 2 * size + 3; // first screen line below the grid

    // replay the tour one move at a time
    for (int step = 1; step <= total_moves; step++) {
      int square = tour[step - 1];
      if (step > 1) {
        solver.drawSquare(step - 1, false); // the square the knight just left gets its number
      }
      solver.drawSquare(step, true); // the knight lands on the new square

      moveCursor(running_info, 1);
      cout << "Move " << step << " of " << total_moves;
      cout << "  (row " << board.get_row(square) << ", col " << board.get_col(square) << ")" << endl;

      //if user chooses to step it manually
      if (delay_ms > 0) {
        waitFor(delay_ms);
      } else {
        cout << "Enter = next move.  q then Enter = skip to the end: ";
        getline(cin, line);
        if (line == "q") {
          break;
        }
      }
    }

    // finished board with every move number showing
    clearScreen();
    cout << "Tour found" << endl;
    solver.printBoard(total_moves, false);
  }
  cout << "dfs calls: " << solver.callCount() << endl;

  return 0;
}

