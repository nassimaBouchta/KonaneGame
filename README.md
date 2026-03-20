# KONANE - Hawaiian Checkers

A complete console-based implementation of the traditional Hawaiian game KONANE (also known as "Hawaiian Checkers") developed as part of the Programming Techniques module at 1CS engineering cycle.


## 🎮 About the Game

KONANE is a traditional combinatorial strategy game originating from Hawaii, practiced long before contact with European explorers. Known also as "Hawaiian Checkers," it was particularly appreciated by Hawaiian nobility as a tool for strategic training. Ancient boards carved into volcanic rock on the islands of Hawaii attest to its cultural significance in Polynesian civilization.

This project implements KONANE in C with three progressive versions:
- Human vs Human
- Human vs Simple AI (random moves)
- Human vs Advanced AI (heuristic-based)

## ✨ Features

- **Complete KONANE rule enforcement** including mandatory orthogonal jumps and multi-capture chains
- **7×7 game board** with intuitive A–G (columns) and 1–7 (rows) coordinate system
- **Three game modes**: Human vs Human, Human vs Simple AI, Human vs Advanced AI
- **Hint system** powered by the advanced AI (3 hints per player)
- **Robust input validation** and informative error messages
- **Modular code architecture** for easy maintenance and extension

## 📜 Game Rules

### Initial Setup
- The board is fully filled at game start in a strict alternating pattern
- Cells where (i+j) is even contain Black stones (25 stones)
- Odd cells contain White stones (24 stones)
- The starting player is randomly determined

### Opening Phase
1. **Black** must remove one stone from authorized positions: corners (A1, A7, G1, G7) or center (D4)
2. **White** then removes a stone orthogonally adjacent to Black's removal

### Movement and Captures
- All movements are **mandatory orthogonal jumps** (horizontal or vertical only)
- Jumps can be of any distance, capturing all opponent pieces in between
- Players must chain multiple jumps as long as captures are possible
- A turn ends only when no further jumps are available

### Winning Condition
A player wins when their opponent has **no legal moves** remaining.


