#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "doctest.h"
#include "src/Algo.h"
#include "src/PathNode.h"
#include <sstream>
#include <cstdio>

// Đọc cạnh vô hướng "(u,v,w)" -> weightMatrix[u][v] = weightMatrix[v][u] = w
static inline void loadUndirectedEdges(const char *file, double weightMatrix[100][100])
{
    std::ifstream fin(file);
    REQUIRE(fin.is_open());
    std::string line;
    while (std::getline(fin, line))
    {
        int u = 0, v = 0;
        double w = 0;
        if (sscanf(line.c_str(), "(%d,%d,%lf)", &u, &v, &w) == 3 && u >= 0 && u < 100 && v >= 0 && v < 100)
            weightMatrix[u][v] = weightMatrix[v][u] = w;
    }
}

// Đọc cạnh vô hướng "(u,v,d,p)" -> distMatrix = d, riskMatrix = p (đối xứng)
static inline void loadRiskEdges(const char *file, double distMatrix[100][100], double riskMatrix[100][100])
{
    std::ifstream fin(file);
    REQUIRE(fin.is_open());
    std::string line;
    while (std::getline(fin, line))
    {
        int u = 0, v = 0;
        double d = 0, p = 0;
        if (sscanf(line.c_str(), "(%d,%d,%lf,%lf)", &u, &v, &d, &p) == 4 && u >= 0 && u < 100 && v >= 0 && v < 100)
        {
            distMatrix[u][v] = distMatrix[v][u] = d;
            riskMatrix[u][v] = riskMatrix[v][u] = p;
        }
    }
}

// Dòng thứ i "(x,y,z)" -> coords[i]
static inline void loadCoords3D(const char *file, int coords[100][3])
{
    std::ifstream fin(file);
    REQUIRE(fin.is_open());
    std::string line;
    int i = 0;
    while (i < 100 && std::getline(fin, line))
        if (sscanf(line.c_str(), "(%d,%d,%d)", &coords[i][0], &coords[i][1], &coords[i][2]) == 3)
            ++i;
}

// Dòng thứ i "(x,y)" -> coords[i]
static inline void loadCoords2D(const char *file, int coords[100][2])
{
    std::ifstream fin(file);
    REQUIRE(fin.is_open());
    std::string line;
    int i = 0;
    while (i < 100 && std::getline(fin, line))
        if (sscanf(line.c_str(), "(%d,%d)", &coords[i][0], &coords[i][1]) == 2)
            ++i;
}

#endif
