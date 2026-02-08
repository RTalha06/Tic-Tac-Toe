Tic-Tac-Toe(C++)

Overview:
  This repository contains a Tic-Tac-Toe game made with C++ where person plays against an AI on a standard 3x3 board following regular tic-tac-toe rules. The game runs completely on the terminal.

Features:
  - Computer vs Human gameplay
  - 3x3 board displayed im the console
  - Win, loss, and draw detection
  - Input validation for invalid or occupied positions
  - AI that chooses moves strategically

AI Logic:
  The AI evaluates each possible move based on a set of priorities in the order of:
    - Play a winning move if availible
    - Block the player's winning move if they have one
    - Choose a position that is part of the greatest number of unblocked rows, columns, diagonals, or anti diagonals

How to Play:
  - Compile and run the program
  - Choose if you want to go first or second
  - Enter the number that corresponds to the position where you want to place X
  - The AI makes its move automatically
  - The game ends when either the player or the AI wins, or if there's a draw.

Build and Run:
g++ tictactoe.cpp -o tictactoe.exe
tictactoe.exe

Technologies Used:
  - C++
  - Standard Library:
      - iostream(input/output)
      - cstdlib(random numbers)
      - ctime(random number generator)

Purpose:
  The program was created to practice:
    - Arrays and indexing
    - Functions and referencing
    - Game logic and state evaluation
    - Simple AI decision making

