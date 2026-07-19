#include "Graph.h"
#include <algorithm>

Vertex * Graph::findVertexById(int id)
{
    for (size_t i = 0; i < vertices.size(); i++)
    {
        if (vertices[i].id == id) // если ID совпадает
        {
            return &vertices[i]; 
        }
    }
    return NULL; 
}


bool Graph::isEdgeBlocked(int fromID, int toID)
{
    Vertex* vf = findVertexById(fromID);
    Vertex* vt = findVertexById(toID);

    if (vf == NULL || vt == NULL) // Проверка на заблокированность дорог
    {
        return true;
    }

    for (size_t i = 0; i < obstacles.size(); i++)
    {
       
        if (obstacles[i].IntersectsSegment(vf->x, vf->y, vt->x, vt->y))
        {
            return true; // Если хотя бы одно препятствие пересекает отрезок — ребро блокировано
        }
    }
    return false; 
}


int Graph::addVertex(const string& name, int x, int y)
{
    Vertex v{}; 
    v.id = nextId;
    nextId++; 
    v.name = name;
    v.x = x;
    v.y = y;

    vertices.push_back(v);
    adj[v.id] = vector<pair<int, double>>(); 

    return v.id;
}


bool Graph::addEdge(int fromID, int toID, double distance)
{
    if (fromID == toID)
    {
        return false;
    }


    if (adj.find(fromID) == adj.end() || adj.find(toID) == adj.end())  // Проверка на единую вершину
    {
        return false;
    }

    vector<pair<int, double>>& neighbors = adj[fromID];
    for (size_t i = 0; i < neighbors.size(); i++) // Проверка на существование
    {
        if (neighbors[i].first == toID)
        {
            return false; 
        }
    }

    if (isEdgeBlocked(fromID, toID))
    {
        return false;
    }
    Edge e{}; 
    e.fromID = fromID;
    e.toID = toID;
    e.distance = distance;
    edges.push_back(e);

    adj[fromID].push_back(make_pair(toID, distance));
    adj[toID].push_back(make_pair(fromID, distance));

    return true;
}

bool Graph::removeVertex(int id)
{
    bool found = false;// Удалось ли найти вершину
    for (size_t i = 0; i < vertices.size(); i++)
    {
        if (vertices[i].id == id)
        {
            vertices.erase(vertices.begin() + i); 
            found = true;
            break; 
        }
    }
    if (!found)
    {
        return false;
    }

    vector<Edge> temp_edges; 
    for (size_t i = 0; i < edges.size(); i++)
    {

        if (edges[i].fromID != id && edges[i].toID != id)
        {
            temp_edges.push_back(edges[i]);
        }
    }
    edges = temp_edges; 

    for (auto& kv : adj) // Все элементы смежности
    {
        vector<pair<int, double>>& list = kv.second; //Список соседей
        vector<pair<int, double>> temp_list;        

        for (size_t i = 0; i < list.size(); i++)
        {
            if (list[i].first != id)
            {
                temp_list.push_back(list[i]); 
            }
        }
        list = temp_list; 
    }


    adj.erase(id);
    return true;
}

bool Graph::removeEdge(int fromID, int toID)
{

    bool found = false; // Найдено ли ребро
    vector<Edge> temp_edges;
    for (size_t i = 0; i < edges.size(); i++)
    {

        if ((edges[i].fromID == fromID && edges[i].toID == toID) ||
            (edges[i].fromID == toID && edges[i].toID == fromID))
        {
            found = true; 
        }
        else
        {
            temp_edges.push_back(edges[i]); 
        }
    }
    if (!found)
    {
        return false;
    }
    edges = temp_edges; 

    vector<pair<int, double>>& listFrom = adj[fromID]; // Соседи вершины
    vector<pair<int, double>> tempFrom;
    for (size_t i = 0; i < listFrom.size(); i++)
    {
        if (listFrom[i].first != toID)
        {
            tempFrom.push_back(listFrom[i]);
        }
    }
    listFrom = tempFrom;

    vector<pair<int, double>>& listTo = adj[toID];
    vector<pair<int, double>> tempTo;
    for (size_t i = 0; i < listTo.size(); i++)
    {
        if (listTo[i].first != fromID)
        {
            tempTo.push_back(listTo[i]);
        }
    }
    listTo = tempTo;

    return true;
}

void Graph::addObstacle(int x, int y, int w, int h)
{
    Obstacle ob{};
    ob.x = x; ob.y = y; ob.width = w; ob.height = h;
    obstacles.push_back(ob);
    // Проверка всех существующих рёбер на пересечение с новым препятствием
    vector<Edge> survivingEdges;
    for (size_t i = 0; i < edges.size(); i++)
    {
        Vertex* vf = findVertexById(edges[i].fromID);
        Vertex* vt = findVertexById(edges[i].toID);
        if (vf != NULL && vt != NULL)
        {
            if (!ob.IntersectsSegment(vf->x, vf->y, vt->x, vt->y))
            {
                survivingEdges.push_back(edges[i]);
            }
            else
            {
                auto& adjFrom = adj[edges[i].fromID];
                for (size_t j = 0; j < adjFrom.size(); j++)
                {
                    if (adjFrom[j].first == edges[i].toID)
                    {
                        adjFrom.erase(adjFrom.begin() + j);
                        break;
                    }
                }
                auto& adjTo = adj[edges[i].toID];
                for (size_t j = 0; j < adjTo.size(); j++)
                {
                    if (adjTo[j].first == edges[i].fromID)
                    {
                        adjTo.erase(adjTo.begin() + j);
                        break;
                    }
                }
            }
        }
        else
        {
            survivingEdges.push_back(edges[i]);
        }
    }
    edges = survivingEdges;
}

bool Graph::removeObstacle(int index)
{
    if (index < 0 || index >= (int)obstacles.size()) 
    {
        return false;
    }
    obstacles.erase(obstacles.begin() + index);
    return true;
}

void Graph::clear()
{
    vertices.clear();
    edges.clear();
    obstacles.clear();
    adj.clear();
    nextId = 0;
}

int Graph::addVertexWithId(int id, const string& name, int x, int y)
{
    Vertex v{};
    v.id = id;         
    v.name = name;
    v.x = x;
    v.y = y;

    vertices.push_back(v);
    adj[v.id] = vector<pair<int, double>>(); 
    if (id >= nextId)
    {
        nextId = id + 1;
    }

    return v.id;
}

Vertex* Graph::getVertexById(int id)
{
    return findVertexById(id);
}