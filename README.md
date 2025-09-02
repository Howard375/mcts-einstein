# Einstein-MCTS (AI Course Project)

This repository contains my **C++ implementation of Monte Carlo Tree Search (MCTS)**, developed as part of the **"Artificial Intelligence" course**.  

> ⚠️ Note: The original game *EinStein würfelt nicht!* is provided by the university and is **not included** in this repository.  
> This project only contains my algorithm implementation.

## Project Overview
The goal of this course project is to demonstrate:
- Implementing an AI for the board game *EinStein würfelt nicht!* using MCTS.

Key component:
- **MCTS algorithm** implemented from scratch in C++

## Demo
Watch the demo here: https://youtu.be/V4xwQ3ix-ss

## Description
- **Search count**: By default, the MCTS performs **250,000 simulations** per move.  
  - To change this, modify **line 45** in `main.cpp` and recompile.  
- **Execution time**: Each decision takes about **5 seconds** with the default setting (tested manually).  

### Chessboard Position Indexing
The board positions are represented by IDs as follows:

01 02 03 04 05\
06 07 08 09 10\
11 12 13 14 15\
16 17 18 19 20\
21 22 23 24 25

### Available Commands
- **Get initial chess position**
```
ini [chessColor]
```
- chessColor = R (Red) or B (Blue)

- **Get next step**
(Use 0 if a chess piece is not on the board)
```
get [chessColor] [diceResult] 6*[blueChessPosition] 6*[redChessPosition]
```
- chessColor = R or B
- diceResult = 1-6
- Example
```
get R 3 01 02 03 04 05 06 11 12 13 14 15 16
```

- **Exit program**
```
exit
```

## Requirements
- C++17 compatible compiler (e.g., g++)

## Usage
Compile the project:
```bash
g++ -std=c++17 src/main.cpp -o main.exe
```