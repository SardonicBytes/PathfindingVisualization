#include <vector>
#include "Node.h"


/*
	Print the step on each node
	Then expand to DFS
	Animate the tracd path
*/








using namespace std;

class AiSnake
{
public:

#define ROWS 20 // 17
#define COLS 40 // 26
#define NODE_SIZE 40

	int frameCounter = 0;

	vector<vector<Node>> grid; // 2D vector of Nodes

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation
	void PlaceDifficultTerrain(); // one random area of nodes that cost more to traverse


	std::vector<Node*> GetNeighbors(Node* node);

	Node* start;
	Node* end;

	void BFS(Node* start, Node* end);
	std::vector<Node*> bfsTracedPath; // the path that BFS found
	Color BfsColor = Color{ 220, 0, 0, 255 };

	void DFS(Node* start, Node* end);
	std::vector<Node*> dfsTracedPath; // the path that DFS found
	Color DfsColor = Color{ 0, 121, 241, 255 };

	void Dijkstra(Node* start, Node* end);
	std::vector<Node*> dijkstraTracedPath; // the path that dijkstras found
	Color dijkstraColor = Color{ 255, 161, 0, 255 };

	void AStar(Node* start, Node* end);
	std::vector<Node*> aStarTracedPath; // the path that A* found
	Color aStarColor = Color{ 255, 0, 161, 255 };

	void ResetVisited(); // marks every node in the grid as not visited

	std::vector<Node*>* currentPathToRender = nullptr; // which traced path is being animated
	Color currentPathColor = RED;
	void SetCurrentPath(std::vector<Node*>& path, Color color);
	void HandleInput(); // B = BFS, D = DFS, J = Dijkstra, A = AStar, R = new map

	int currentAlgorithm = KEY_D; // the key of the selected algorithm
	void RunAlgorithm(int key); // searches the current map again and shows the result

};