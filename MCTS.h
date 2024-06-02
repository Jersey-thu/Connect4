#ifndef MCTS_H
#define MCTS_H

#include "Node.h"
#include <cmath>
#include <ctime>

class MCTS {
public:
    MCTS(int M, int N, const int *top, int **board, int noX, int noY);
    ~MCTS();
    Node* run(float seconds);

    int M, N;
    int noX, noY;
    Node *root;

    Node* select(Node *node);
    Node* expand(Node *node);
    int simulate(Node *node);
    void backpropagate(Node *node, int result);
    // std::vector<Node *> getValidMoves(Node *node);
    // bool isTerminal(Node *node);
    inline int getWin(Node *node);
    inline int getWin(bool player, int x, int y, int **board, int *top);
    Node* getBestChild(Node *node, double factor);
};

#endif // MCTS_H
