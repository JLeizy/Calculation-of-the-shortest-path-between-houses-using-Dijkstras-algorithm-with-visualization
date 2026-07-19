#pragma once
#include "Graph.h"
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

class PathFinder
{
public:
    vector<int> findShortestPath(Graph& graph, int startId, int endId, double& outDistance)
    {
        outDistance = -1.0;

        // ѕолучаем ссылку на список смежности нашего графа
        auto& adj = graph.getAdjacency();

        // существуют ли вообще стартовое и конечное здани€ на карте?
        if (adj.find(startId) == adj.end() || adj.find(endId) == adj.end())
        {
            return {}; 
        }

        const double INF = 1e18;
        map<int, double> dist;   // “аблица рассто€ний длина пути от старта
        map<int, int> prev;      // “аблица предков:ID предыдущего здани€ в пути

        // »нициализаци€ таблиц
        for (auto& kv : adj)
        {
            int vertexId = kv.first;
            dist[vertexId] = INF;
            prev[vertexId] = -1;
        }
        dist[startId] = 0.0;

        // «аполн€ем список непосещЄнных зданий
        vector<int> unvisited;
        for (auto& kv : adj)
        {
            unvisited.push_back(kv.first);
        }

        while (!unvisited.empty()) //непосещенные точки
        {
            //ищем среди непосещенных зданий то, у которого сейчас минимальный путь
            int u = -1;
            double minDist = INF;
            for (size_t i = 0; i < unvisited.size(); i++)
            {
                int currentId = unvisited[i];
                if (dist[currentId] < minDist)
                {
                    minDist = dist[currentId];
                    u = currentId;
                }
            }
            if (u == -1 || u == endId)
            {
                break;
            }

            // ”дал€ем текущее здание  из списка
            for (size_t i = 0; i < unvisited.size(); i++)
            {
                if (unvisited[i] == u)
                {
                    unvisited.erase(unvisited.begin() + i);
                    break;
                }
            }
            // ќбход всех соседей
            vector<pair<int, double>>& neighbors = adj[u];
            for (size_t i = 0; i < neighbors.size(); i++)
            {
                int v = neighbors[i].first;
                double w = neighbors[i].second;

                if (dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                }
            }
        }

        // ”далось ли найти путь до конечной точки?
        if (dist[endId] == INF)
        {
            return {};
        }
        outDistance = dist[endId];

        vector<int> path;
        for (int at = endId; at != -1; at = prev[at])
        {
            path.push_back(at);
        }

        reverse(path.begin(), path.end());

        return path;
    }
};