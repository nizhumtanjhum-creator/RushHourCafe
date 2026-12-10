# Rush Hour Cafe
### A 2D Cafe Simulation Game

**Course:** CSE208 – Algorithms Lab  
**Section:** 250-D2  
**Semester:** Fall 2026  

**Language:** C  
**Graphics Library:** Raylib  
**IDE:** Code::Blocks  

## Project Overview

Rush Hour Cafe is a 2D cafe simulation game where the player works as a cafe staff member and manages customer orders during busy hours. The main goal is to prepare food and serve customers before they lose their patience.

I developed this game using C programming and the Raylib graphics library. I also included two algorithms, Merge Sort and Prim's Minimum Spanning Tree (MST), to apply the concepts learned in the Algorithms Lab course.

## Game Features

- 2D cafe environment with different areas.
- Player movement around the cafe.
- Three customer tables.
- Random customer orders.
- Food preparation and cooking system.
- Cooking time management.
- Food serving system.
- Customer patience tracking.
- Score and combo system.
- Game over and restart options.
- Order sorting using Merge Sort.
- Cafe location visualization using Prim's MST.

## Algorithms Implemented

### 1. Merge Sort

Merge Sort is used to arrange customer orders according to their remaining patience. Orders with less patience appear first, making it easier to identify which customers need to be served earlier.

### 2. Prim's Minimum Spanning Tree (MST)

Prim's algorithm is used to find the Minimum Spanning Tree among six cafe locations. I calculated the distances between the locations using Euclidean distance. The connections are then displayed visually in the game.

## Tools and Technologies

- C Programming Language
- Raylib Graphics Library
- Code::Blocks IDE
- GCC Compiler

## Project Structure
RushHourCafe
--> main.c
--> RushHourCafe.cbp
## How to Run the Project

1. Install Code::Blocks with a GCC compiler.
2. Install and configure the Raylib library.
3. Open `RushHourCafe.cbp` in Code::Blocks.
4. Build and run the project.

## Project Objective

The main purpose of this project is to build an interactive cafe simulation game and use the algorithms covered in the Algorithms Lab course. While working on it, I got practical experience with Merge Sort and Prim's MST and learned how these algorithms can be used in a real project.
