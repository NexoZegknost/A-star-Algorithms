#ifndef PATHNODE_H
#define PATHNODE_H

#include <string>

struct PathNode
{
    std::string name;
    double f;
    double g;
    double h;
    PathNode *next;
    double pSafe = 1.0;
};

void printPath(PathNode *head);
void freePath(PathNode *head);

#endif
