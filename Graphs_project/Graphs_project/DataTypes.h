#pragma once
#include <string>
#include <algorithm>

using namespace std;

class Vertex // Вершина графа
{
public:
    int id;
    string name;
    int x, y;
};

class Edge // Дорога (ребро графа)
{
public:
    int fromID; // ID здания, откуда дорога начинается
    int toID;   // ID здания, где дорога заканчивается
    double distance;
};

class Obstacle //Препятствие 
{
public:
    int x, y, width, height;

    bool IntersectsSegment(int p1x, int p1y, int p2x, int p2y) // Пересекает ли дорога препятствие
    {
        // Если одна из точек внутри прямоугольника
        if (PointInRect(p1x, p1y) || PointInRect(p2x, p2y))
        {
            return true;
        }

        // Стороны препядствия
        int left = x;
        int top = y;
        int right = x + width;
        int bottom = y + height;

        // Проверяем пересечение со сторонами
        return SegmentsIntersect(p1x, p1y, p2x, p2y, left, top, left, bottom) ||
            SegmentsIntersect(p1x, p1y, p2x, p2y, left, bottom, right, bottom) ||
            SegmentsIntersect(p1x, p1y, p2x, p2y, right, bottom, right, top) ||
            SegmentsIntersect(p1x, p1y, p2x, p2y, right, top, left, top);
    }

private:
    bool PointInRect(int px, int py) // Точка внутри прямоугольника?
    {
        return (px >= x) && (px <= x + width) && (py >= y) && (py <= y + height);
    }

    int Orientation(int px, int py, int qx, int qy, int rx, int ry) //0 — точки лежат на одной прямой, 1 — поворот по часовой стрелке, 2 — поворот против часовой стрелки. 
    {
        int cross = (qy - py) * (rx - qx) - (qx - px) * (ry - qy);
        if (cross == 0)
        {
            return 0;
        }
        if (cross > 0) 
        {
            return 1;
        }
        else 
        {
            return 2;
        }
    }

    // Лежит ли точка на отрезке?
    bool PointOnSegment(int px, int py, int qx, int qy, int rx, int ry)
    {
        
        int minX;
        if (px < rx) 
        {
            minX = px;
        }
        else 
        {
            minX = rx;
        }

        int maxX;
        if (px > rx) 
        {
            maxX = px;
        }
        else 
        {
            maxX = rx;
        }

        int minY;
        if (py < ry) 
        {
            minY = py;
        }
        else 
        {
            minY = ry;
        }

        int maxY;
        if (py > ry) 
        {
            maxY = py;
        }
        else
        {
            maxY = ry;
        }

        return (qx >= minX) && (qx <= maxX) && (qy >= minY) && (qy <= maxY);
    }

    // Пересекаются ли отрезки
    bool SegmentsIntersect(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy)
    {
        int o1 = Orientation(ax, ay, bx, by, cx, cy);
        int o2 = Orientation(ax, ay, bx, by, dx, dy);
        int o3 = Orientation(cx, cy, dx, dy, ax, ay);
        int o4 = Orientation(cx, cy, dx, dy, bx, by);

        if ((o1 != o2) && (o3 != o4))
        {
            return true;
        }

        if (o1 == 0 && PointOnSegment(ax, ay, cx, cy, bx, by))
        {
            return true;
        }
        if (o2 == 0 && PointOnSegment(ax, ay, dx, dy, bx, by)) 
        {
            return true;
        }
        if (o3 == 0 && PointOnSegment(cx, cy, ax, ay, dx, dy)) 
        {
            return true;
        }
        if (o4 == 0 && PointOnSegment(cx, cy, bx, by, dx, dy))
        {
            return true;
        }

        return false; // Ничего не выполнено - не пересекаются
    }
};