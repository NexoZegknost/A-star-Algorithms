#include "PathNode.h"
#include <iostream>

using namespace std;

void printPath(PathNode *head, bool showProb)
{
    cout << "Solution Path:\n";
    while (head != nullptr)
    {
        cout << "Node: " << head->name
             << " | f: " << head->f
             << " | g: " << head->g
             << " | h: " << head->h;
        if (showProb)
        {
            cout << " | pSafe: " << head->pSafe;
        }
        cout << "\n";
        head = head->next;
    }
}

void freePath(PathNode *head)
{
    while (head != nullptr)
    {
        PathNode *temp = head;
        head = head->next;
        delete temp;
    }
}