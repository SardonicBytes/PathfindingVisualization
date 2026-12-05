# Pathfinding Visualization

Animates the paths found by BFS, DFS, Dijkstra and A* on a random grid, written in C++ with raylib.

![Pathfinding demo](Pathfinding.gif)

## Controls

| Key | Action |
|---|---|
| B | Run BFS |
| D | Run DFS |
| J | Run Dijkstra |
| A | Run A* |
| R | Generate a new map (keeps the selected algorithm) |

## The map

- 30% of the tiles are blocked (dark grey).
- **S** is the start (blue) and **E** is the end (green).
- Patches of difficult terrain are shaded from white (cost 1) to red (cost 5). Moving onto a tile costs its difficulty.
- Each tile the search visited shows its step number: the tile count from the start for BFS and DFS, and the path cost from the start for Dijkstra and A*.

## Algorithms

| Algorithm | Uses terrain cost | Path found |
|---|---|---|
| BFS | No | Fewest tiles |
| DFS | No | Any path, usually not the shortest |
| Dijkstra | Yes | Cheapest |
| A* | Yes | Cheapest, usually exploring fewer tiles than Dijkstra by heading toward the goal (Manhattan distance heuristic) |

## Building

Open `RaylibInClass.sln` in Visual Studio 2022 and build. Requires the raylib 6.2.0 NuGet package.
