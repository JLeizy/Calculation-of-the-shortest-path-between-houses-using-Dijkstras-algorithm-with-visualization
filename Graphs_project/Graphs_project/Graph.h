#pragma once
#include "DataTypes.h"
#include <vector>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

class Graph {
private:
    vector<Vertex> vertices; // все вершины
    vector<Edge> edges; // все ребра
    vector<Obstacle> obstacles; // все препятствия
    map<int, vector<pair<int, double>>> adj; // список смежности Ключ — ID здания, значение — список пар <ID соседа, расстояние до него>.
    int nextId = 0;

    Vertex* findVertexById(int id); // Поиск вершины по заданному ID
    bool isEdgeBlocked(int fromID, int toID); // Пересекает ли прямая дорога между двумя вершинами какое-либо препятствие

public:
    Graph() = default;

    int addVertex(const string& name, int x, int y);
    int addVertexWithId(int id, const string& name, int x, int y);
    bool addEdge(int fromID, int toID, double distance);
    bool removeVertex(int id);
    bool removeEdge(int fromID, int toID);
    void addObstacle(int x, int y, int w, int h);
    bool removeObstacle(int index);
    void clear();

    vector<Vertex>& getVertices() 
    { 
        return vertices; 
    }
    vector<Edge>& getEdges() 
    { 
        return edges; 
    }
    vector<Obstacle>& getObstacles() 
    { 
        return obstacles; 
    }
    map<int, vector<pair<int, double>>>& getAdjacency() 
    { 
        return adj; 
    }

    Vertex* getVertexById(int id); // Чтобы форма могла получить информацию о здании 
};