#ifndef PATHNODE_H
#define PATHNODE_H

#include <string>

struct PathNode
{
    std::string name;   // nhãn node: chỉ số đỉnh, toạ độ, hoặc hướng di chuyển
    double f;           // f(n) = g(n) + h(n)
    double g;           // chi phí thực từ start tới node này
    double h;           // heuristic ước lượng tới goal
    PathNode *next;     // node tiếp theo trên đường đi
    double pSafe = 1.0; // Task 3: xác suất an toàn tích luỹ P_safe từ start tới node này
};

void printPath(PathNode *head);
void freePath(PathNode *head);

#endif
