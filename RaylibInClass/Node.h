#include "raylib.h"
#include <string>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY; // default for all blocked nodes
    bool blocked = false;
    bool startEnd = false;
    Node* parent = nullptr; // the node that led to this node in the path finding
    float step = -1;
    float difficulty = 1; // the cost to traverse this node, 1 to 5

    bool visited = false; // whether we have visited this node in this current path finding or not
    float distanceToGoal = 0;

    std::string text = "";

    // row, col, position, size
    Node(int r, int c, Vector2 pos, float s, float h = 0)
    {
        row = r;
        col = c;
        position = pos;
        size = s;
        distanceToGoal = h;
    }



    // white at difficulty 1, red at difficulty 5
    Color GetTerrainColor()
    {
        return ColorLerp(WHITE, RED, (difficulty - 1) / 4);
    }

    void DrawTerrain()
    {
        DrawRectangle(position.x, position.y, size, size, GetTerrainColor());
    }

    void DrawPath()
    {
        DrawRectangle(position.x, position.y, size, size, fillColor);
    }


    void Draw()
    {

        if (blocked || startEnd)
            DrawRectangle(position.x, position.y, size, size, fillColor);

        DrawRectangleLines(position.x, position.y, size, size, outlineColor);





        int textHeight = 16; // Font Size ~ Text Height
        int textWidth = MeasureText(text.c_str(), textHeight); // text width


        DrawText(text.c_str(),
            position.x + size / 2 - textWidth / 2,
            position.y + size / 2 - textHeight / 2,
            textHeight,
            BLACK);
    }
};