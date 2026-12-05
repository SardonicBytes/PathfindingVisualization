#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <algorithm>
#include <iostream>
#include <stack>
#include <climits>
#include <functional>
#include <format>

void AiSnake::Main()
{
	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Ai Snake Game");
	SetTargetFPS(10);

	SetRandomSeed(time(0)); // seed once and after InitWindow (it sets its own seed), so every new map is different
	Start();

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		Update();
		EndDrawing();
	}

	CloseWindow();
}


Node* FindAnUnblockedNode(vector<vector<Node>>& grid)
{
	int ranRow, randCol;

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void AiSnake::Start()
{
	grid.clear(); // throw away the old map

	// populate the grid
	for (int row = 0; row < ROWS; row++)
	{
		vector<Node> rowNodes;
		float y = NODE_SIZE * row;
		for (int col = 0; col < COLS; col++)
		{
			float x = NODE_SIZE * col;
			Node node = Node(row, col, { x, y }, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked

	for (int i = 0; i < blockedPercentage; i++)
		FindAnUnblockedNode(grid)->blocked = true;



	start = FindAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = FindAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";


	for (int i = 0; i < 6; i++)
		PlaceDifficultTerrain();


	RunAlgorithm(currentAlgorithm);
}

void AiSnake::PlaceDifficultTerrain()
{
	Node* center = FindAnUnblockedNode(grid);
	int radius = GetRandomValue(1, 5);

	for (int row = 0; row < grid.size(); row++)
	{
		for (int col = 0; col < grid[row].size(); col++)
		{
			// squares away from the center, moving only to adjacent nodes (no diagonals)
			int distance = abs(row - center->row) + abs(col - center->col);

			if (distance > radius)
				continue;

			float difficulty = radius - 0.5f * distance; // the peak equals the radius

			// where areas overlap keep the hardest one, and never go below the default of 1
			if (difficulty > grid[row][col].difficulty)
				grid[row][col].difficulty = difficulty;
		}
	}
}

void AiSnake::RunAlgorithm(int key)
{
	currentAlgorithm = key;

	if (key == KEY_B)
	{
		BFS(start, end);
		SetCurrentPath(bfsTracedPath, BfsColor);
	}
	else if (key == KEY_D)
	{
		DFS(start, end);
		SetCurrentPath(dfsTracedPath, DfsColor);
	}
	else if (key == KEY_J)
	{
		Dijkstra(start, end);
		SetCurrentPath(dijkstraTracedPath, dijkstraColor);
	}
	else if (key == KEY_A)
	{
		AStar(start, end);
		SetCurrentPath(aStarTracedPath, aStarColor);
	}
}

void AiSnake::ResetVisited()
{
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].visited = false;
}

void AiSnake::SetCurrentPath(std::vector<Node*>& path, Color color)
{
	currentPathToRender = &path;
	currentPathColor = color;
	frameCounter = 0; // start the animation from the beginning of the new path

	// show the step on every node the search visited, clear the rest (but keep "S" and "E")
	for (int row = 0; row < grid.size(); row++)
	{
		for (int col = 0; col < grid[row].size(); col++)
		{
			Node& node = grid[row][col];

			if (node.startEnd)
				continue;

			if (node.visited)
				node.text = std::format("{:1.0f}", node.step);
			else
				node.text = "";
		}
	}
}

void AiSnake::HandleInput()
{
	// GetKeyPressed reads queued presses, so quick taps aren't missed at 10 FPS like with IsKeyPressed
	int key = GetKeyPressed();

	while (key != 0)
	{
		if (key == KEY_B || key == KEY_D || key == KEY_J || key == KEY_A)
			RunAlgorithm(key);
		else if (key == KEY_R)
			Start(); // new map, keeps the selected algorithm

		key = GetKeyPressed();
	}
}

void AiSnake::Update()
{
	frameCounter++;

	HandleInput();

	std::vector<Node*>& path = *currentPathToRender;

	// the terrain goes underneath the path
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			grid[i][j].DrawTerrain();

	for (int i = 0; i < path.size(); i++)
	{
		Node* node = path[i];

		if (node == end)
			continue; // leave the end node's green colour and "E" alone

		// compare with i instead of node->step, i starts at 0 and the steps on the path start at 1
		if (frameCounter % path.size() == i)
			node->fillColor = currentPathColor;
		else
			node->fillColor = node->GetTerrainColor();

		node->DrawPath();
	}


	// go through the entire grid and draw each node
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			grid[i][j].Draw();
}


void AiSnake::BFS(Node* start, Node* end)
{
	ResetVisited();
	bfsTracedPath.clear();

	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;
	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.front();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;
				neighbor->step = current->step + 1;
				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found.\n";
}

void AiSnake::DFS(Node* start, Node* end)
{
	ResetVisited();
	dfsTracedPath.clear();

	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;
	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				dfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(dfsTracedPath.begin(), dfsTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;
				neighbor->step = current->step + 1;
				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found.\n";
}


Node* GetLowestStep(std::queue<Node*> queue)
{
	Node* lowest = nullptr;

	while (!queue.empty())
	{
		Node* current = queue.front();
		queue.pop();

		if (lowest == nullptr || current->step < lowest->step)
		{
			lowest = current;
		}
	}

	return lowest;
}

void AiSnake::Dijkstra(Node* start, Node* end)
{
	ResetVisited();
	dijkstraTracedPath.clear();

	// step is the shortest known distance from start, so every node begins at "infinity"
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].step = FLT_MAX;

	// (distance, node) pairs, greater makes the smallest distance come out first
	typedef std::pair<float, Node*> QueueEntry;
	std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> openSet; // stores in vector, sorts by greater

	start->step = 0;
	openSet.push({ 0, start });

	while (!openSet.empty())
	{
		Node* current = openSet.top().second;
		openSet.pop();

		if (current->visited)
			continue; // an outdated entry, this node was already finished with a shorter distance

		current->visited = true;

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				dijkstraTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(dijkstraTracedPath.begin(), dijkstraTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;

			float newStep = current->step + neighbor->difficulty;

			if (newStep < neighbor->step)
			{
				neighbor->step = newStep;
				neighbor->parent = current;
				openSet.push({ newStep, neighbor });
			}
		}
	}

	std::cout << "No path found.\n";
}

void AiSnake::AStar(Node* start, Node* end)
{
	ResetVisited();
	aStarTracedPath.clear();

	// step is the shortest known distance from start, so every node begins at "infinity"
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].step = FLT_MAX;

	// (distance, node) pairs, greater makes the smallest distance come out first
	typedef std::pair<float, Node*> QueueEntry;
	std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> openSet; // stores in vector, sorts by greater

	start->step = 0;
	openSet.push({ 0, start });

	while (!openSet.empty())
	{
		Node* current = openSet.top().second;
		openSet.pop();

		if (current->visited)
			continue; // an outdated entry, this node was already finished with a shorter distance

		current->visited = true;

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				aStarTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(aStarTracedPath.begin(), aStarTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;

			float newStep = current->step + neighbor->difficulty;

			if (newStep < neighbor->step)
			{
				neighbor->step = newStep;
				neighbor->parent = current;
				neighbor->distanceToGoal = abs(neighbor->col - end->col) + abs(neighbor->row - end->row);
				openSet.push({ newStep + neighbor->distanceToGoal, neighbor });
			}
		}
	}

	std::cout << "No path found.\n";
}



std::vector<Node*> AiSnake::GetNeighbors(Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < ROWS &&
				col < COLS;
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}