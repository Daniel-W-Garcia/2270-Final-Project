# Knight's Tour

CSPB 2270 Final Project

A terminal app for solving a knight's tour. User can pick a board size from 5-8 and a starting square.  
If the square isn't one flagged as impossible, the console with print out an animation of the tour.

## Data structure: graph as an adjacency list

The chessboard is an undirected graph, and the tour is found with a depth-first search with backtracking over that graph.  
To make it a little easier on processing, I used Warnsdorff's rule. 

- Each square is a node. Squares are numbered left to right, top to bottom. On a 5x5 board the top left is node 0 and the bottom right is node 24.
- Two nodes are connected when a knight can jump between them in a legal move. A square in the middle of the board has 8 edges, a corner has only 2.
- I used a vector of vectors to hold all edges for every node. One vector per square lists all possible jumps from that square.

### How the search uses the graph

1. Mark the current node visited and push it onto the tour. Keeping a rolling count of visited nodes.
2. If the tour holds every node, then the knight go through and the rolling count should equal the number of squares in the graph.
3. If not yet complete, pull up that nodes vector of possible moves and filter out visited nodes. Return unvisited ones nodes as options for next jump.
4. Go through each onward move and determine how many moves are available from that jump location.
5. Jump to the node that has the fewest onward options (Warnsdorff's Rule) and call the recursive function. 
6. If none of them lead to a full tour, un-mark the node, pop it off the tour, and return false.
7. Next recursive call will then jump the the next option following Warnsdorff's Rule.

**Note:** Installed an early bail out for squares known to have no possible solutions. Without this, then the program will run forever on the 7 x 7 squares that don't have a solution.   

## How to run it

Should work in any terminal Linux, Mac, or Windows (yuck). I think Windows 11 terminal can handle the ANSI cursor hops, but not sure about the cmd prompt.

Rum:

```
g++ -std=c++20 -o KnightsTour main.cpp KnightGraph.cpp AintItFunnyHowTheKnightMoves.cpp
./KnightsTour
```

### Using it

Three user inputs to start. Then you can replay the tour at a chosen speed.

```
Board size (5 to 8): 5
Start row (0 to 4): 0
Start col (0 to 4): 0
Tour found! Replay speed (1 = slow, 2 = medium, 3 = fast, 0 = step with Enter): 3
```

Rows and columns start at 0 in the top left. Speed 0 lets you step through one move at a time with Enter (hit `q` then Enter to skip to the end).

The screen clears and the knight (♞) hops around the grid, leaving the move number behind on each square it visits. When it finishes you get the whole tour plus the number of `dfs()` calls it took:

```
Tour found
     0    1    2    3    4
   +----+----+----+----+----+
 0 |  1 | 20 |  9 | 14 |  3 |
   +----+----+----+----+----+
 1 | 10 | 15 |  2 | 19 | 24 |
   +----+----+----+----+----+
 2 | 21 |  8 | 23 |  4 | 13 |
   +----+----+----+----+----+
 3 | 16 | 11 |  6 | 25 | 18 |
   +----+----+----+----+----+
 4 |  7 | 22 | 17 | 12 |  5 |
   +----+----+----+----+----+
dfs calls: 25
```

The numbers from 1 to 25 are the order the squares were landed in. 25 calls for 25 squares means the search never had to backtrack.

That's pretty much it. Pretty simple in theory but had way more problems with this than I thought I would.