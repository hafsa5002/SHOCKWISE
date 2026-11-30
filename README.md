# ShockWise – Economic Shock Propagation and Household Impact Simulation System

## About the Project

ShockWise is a C++ command-line application designed to demonstrate how economic shocks spread across interconnected economic sectors and affect households.

The system uses Data Structures and Algorithms (DSA) to represent sector relationships, simulate economic disruptions, analyze impacts, and manage simulation records.

## Project Objectives

- Represent interconnected economic sectors using a graph.
- Simulate the propagation of economic shocks.
- Analyze the impact of shocks on different sectors.
- Explore sector dependencies using graph traversal algorithms.
- Demonstrate practical applications of data structures and algorithms.

## Technologies Used

- C++
- Data Structures and Algorithms
- Object-Oriented Programming
- File Handling
- Visual Studio Code

## DSA Concepts

The project is designed to implement:

- Graph – Representing economic sectors and their dependencies.
- Breadth-First Search (BFS) – Exploring shock propagation.
- Depth-First Search (DFS) – Exploring sector dependencies.
- Singly Linked List – Managing simulation history.
- Binary Search Tree (BST) – Organizing sector and scenario records.
- Queue – Managing simulation requests.
- Stack – Supporting undo operations.
- Max Heap – Ranking sectors according to impact.
- Arrays – Storing numerical simulation data.
- Sorting and Searching – Organizing and retrieving records.

## Project Structure

```text
ShockWise/
├── src/
├── include/
├── data/
├── reports/
├── docs/
├── screenshots/
├── README.md
└── .gitignore
```

## Current Development Status

The project is under development. Features and DSA modules will be implemented and documented progressively.

## Scope and Limitations

ShockWise uses hypothetical economic data and assumed sector dependency coefficients for educational simulation. It is not an official economic forecasting tool.

## How to Compile

After the required C++ compiler is installed, compile the project using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Graph.cpp -o ShockWise.exe
```

## How to Run

On Windows PowerShell:

```powershell
.\ShockWise.exe
```

## Developers

- Add team member names and registration numbers here.

## Course

Data Structures and Algorithms Lab

COMSATS University Islamabad