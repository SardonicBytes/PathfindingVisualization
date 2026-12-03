#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <algorithm>
#include <iostream>
#include <stack>
#include <climits>
#include <functional>

void AiSnake::Main()
{
	Start();

	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Ai Snake Game");
	SetTargetFPS(10);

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
	SetRandomSeed(time(0));
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void AiSnake::Start()
{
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


	BFS(start, end);
	DFS(start, end);
	Dijkstra(start, end);

	SetCurrentPath(dfsTracedPath, DfsColor);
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

	// clear the step numbers of the previous path (but keep "S" and "E")
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			if (!grid[row][col].startEnd)
				grid[row][col].text = "";

	for (int i = 0; i < path.size(); i++)
		if (!path[i]->startEnd)
			path[i]->text = std::to_string(i);
}

void AiSnake::HandleInput()
{
	// GetKeyPressed reads queued presses, so quick taps aren't missed at 10 FPS like with IsKeyPressed
	int key = GetKeyPressed();

	while (key != 0)
	{
		if (key == KEY_B)
			SetCurrentPath(bfsTracedPath, BfsColor);
		else if (key == KEY_D)
			SetCurrentPath(dfsTracedPath, DfsColor);
		else if (key == KEY_J)
			SetCurrentPath(dijkstraTracedPath, dijkstraColor);

		key = GetKeyPressed();
	}
}

void AiSnake::Update()
{
	frameCounter++;

	HandleInput();

	std::vector<Node*>& path = *currentPathToRender;

	for (int i = 0; i < path.size(); i++)
	{
		Node* node = path[i];

		if (node == end)
			continue; // leave the end node's green colour and "E" alone

		// compare with i instead of node->step, the steps get overwritten by each search
		if (frameCounter % path.size() == i)
			node->fillColor = currentPathColor;
		else
			node->fillColor = WHITE;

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

	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;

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

			ResetVisited();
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

	ResetVisited();
	std::cout << "No path found.\n";
}

void AiSnake::DFS(Node* start, Node* end)
{
	ResetVisited();

	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;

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

			ResetVisited();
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

	ResetVisited();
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

	// step is the shortest known distance from start, so every node begins at "infinity"
	for (int row = 0; row < grid.size(); row++)
		for (int col = 0; col < grid[row].size(); col++)
			grid[row][col].step = INT_MAX;

	// (distance, node) pairs, greater makes the smallest distance come out first
	typedef std::pair<int, Node*> QueueEntry;
	std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> openSet;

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

			ResetVisited();
			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;

			int newStep = current->step + 1; // every move costs 1

			if (newStep < neighbor->step)
			{
				neighbor->step = newStep;
				neighbor->parent = current;
				openSet.push({ newStep, neighbor });
			}
		}
	}

	ResetVisited();
	std::cout << "No path found from start to end." << std::endl;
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