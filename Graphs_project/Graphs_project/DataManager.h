#pragma once
#include "Graph.h"
#include <fstream> 
#include <vector>   
#include <string>   

using namespace std;

class DataManager
{
public:
    // Сохранение графа, результатов и скорости в файл
    bool saveToTxt(Graph& graph, const vector<string>& results, const string& filePath, double walkSpeed)
    {
        ofstream file(filePath);
        if (!file)
        {
            return false;
        }

        // Запись зданий
        file << "[Vertices]\n";   // Заголовок секции вершин
        vector<Vertex>& vertices = graph.getVertices();
        for (size_t i = 0; i < vertices.size(); i++)
        {
            file << vertices[i].id << ";" << vertices[i].name << ";" << vertices[i].x << ";" << vertices[i].y << endl;
        }

        // Запись препятствий 
        file << "[Obstacles]\n";   // Заголовок секции препятствий
        vector<Obstacle>& obstacles = graph.getObstacles();
        for (size_t i = 0; i < obstacles.size(); i++)
        {
            file << obstacles[i].x << ";" << obstacles[i].y << ";" << obstacles[i].width << ";" << obstacles[i].height << endl;
        }

        // Запись дорог 
        file << "[Edges]\n";   // Заголовок секции дорог
        vector<Edge>& edges = graph.getEdges();
        for (size_t i = 0; i < edges.size(); i++)
        {
            file << edges[i].fromID << ";" << edges[i].toID << ";" << edges[i].distance << endl;
        }

        // Запись результатов расчёта
        file << "[Results]\n";   // Заголовок секции результатов
        for (const auto& line : results)
        {
            file << line << endl;
        }

        // Запись скорости
        file << "[Speed]\n";   // Заголовок секции скорости
        file << walkSpeed << endl;

        return file.good();
    }

    // Загрузка графа, результатов и скорости из файла
    Graph loadFromTxt(const string& filePath, vector<string>& outResults, double& outSpeed)
    {
        Graph g;
        ifstream file(filePath);
        if (!file)
        {
            return g;
        }

        string line;
        string section = "";   // Текущая секция файла (V, E, O, R, S)
        outResults.clear();
        outSpeed = 83.33; // значение по умолчанию, если секция отсутствует

        while (getline(file, line))
        {
            if (line.empty())   // Пропускаем пустые строки
            {
                continue;
            }

            // Определяем текущую секцию файла по заголовку в квадратных скобках
            if (line == "[Vertices]")
            {
                section = "V";   
                continue;
            }
            if (line == "[Edges]")
            {
                section = "E";   
                continue;
            }
            if (line == "[Obstacles]")
            {
                section = "O";   
                continue;
            }
            if (line == "[Results]")
            {
                section = "R";  
                continue;
            }
            if (line == "[Speed]")
            {
                section = "S";   
                continue;
            }

            // Разбор строки в зависимости от текущей секции
            if (section == "V")   
            {
                size_t p1 = line.find(';');
                size_t p2 = line.find(';', p1 + 1);
                size_t p3 = line.find(';', p2 + 1);

                int id = stoi(line.substr(0, p1));
                string name = line.substr(p1 + 1, p2 - p1 - 1);
                int x = stoi(line.substr(p2 + 1, p3 - p2 - 1));
                int y = stoi(line.substr(p3 + 1));

                g.addVertexWithId(id, name, x, y);
            }
            else if (section == "E")   
            {
                size_t p1 = line.find(';');
                size_t p2 = line.find(';', p1 + 1);

                int from = stoi(line.substr(0, p1));
                int to = stoi(line.substr(p1 + 1, p2 - p1 - 1));
                double dist = stod(line.substr(p2 + 1));

                g.addEdge(from, to, dist);
            }
            else if (section == "O")   
            {
                size_t p1 = line.find(';');
                size_t p2 = line.find(';', p1 + 1);
                size_t p3 = line.find(';', p2 + 1);

                int x = stoi(line.substr(0, p1));
                int y = stoi(line.substr(p1 + 1, p2 - p1 - 1));
                int w = stoi(line.substr(p2 + 1, p3 - p2 - 1));
                int h = stoi(line.substr(p3 + 1));

                g.addObstacle(x, y, w, h);
            }
            else if (section == "R")  
            {
                outResults.push_back(line);
            }
            else if (section == "S")  
            {
                try
                {
                    outSpeed = stod(line);
                }
                catch (...)
                {
                    outSpeed = 83.33;
                }
            }
        }
        return g;
    }
};