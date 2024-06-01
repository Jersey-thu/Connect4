#include "MCTS.h"
#include "Judge.h"
#include <ctime>
#include <iostream>
#include <unistd.h>

MCTS::MCTS(int _M, int _N, const int *_top, int **_board, int _noX, int _noY)
    : M(_M), N(_N), noX(_noX), noY(_noY) {
    this->root = new Node(-1,-1,nullptr,_M,_N,_board,_top,0,0);
    std::srand(std::time(0));
}

MCTS::~MCTS() {
    delete this->root;
}

Node* MCTS::run(float seconds) {
    clock_t start = clock();
    // std::cout << "into run" << std::endl;
    // sleep(1);
    int y = root->mustMove();
    if (y != -1) {
        int x = root->top[y] - 1;
        root->board[x][y] = root->player + 1;
        root->top[y]--;
        if(this->noX == x - 1 && this->noY == y) root->top[y]--;
        root->children[y] = new Node(x, y, root, M, N, root->board, root->top, 0, !root->player);
        return root->children[y];
    }

    //! while (true) {
    //     if((clock() - start) >= seconds * CLOCKS_PER_SEC)
    //         break;
        Node *child = select(root);
        // std::cout << "select: " << child->x << " " << child->y << std::endl;
        // sleep(1);
        // Node *child = expand(node);
        int win = simulate(child);
        // std::cout << "simulate: " << win << std::endl;
        // sleep(1);
        backpropagate(child, win);

    // }
    // Node *bestChild = nullptr;
    // double bestWinRate = -1;
    // for (auto child : root->children) {
    //     double winRate = static_cast<double>(child->wins) / child->visits;
    //     if (winRate > bestWinRate) {
    //         bestWinRate = winRate;
    //         bestChild = child;
    //     }
    // }
    // std::cout << "run end" << std::endl;
    // sleep(1);
    return getBestChild(this->root, 0.0);
    // int x = bestChild->x;
    // int y = bestChild->y;
    // delete root;
    // return new Node(x, y);
}

Node* MCTS::select(Node *node) {
    // while (!node->children.empty()) {
    //     Node *bestChild = nullptr;
    //     double bestValue = -1;
    //     for (auto child : node->children) {
    //         double uctValue = static_cast<double>(child->wins) / child->visits +
    //                           std::sqrt(2 * std::log(node->visits) / child->visits);
    //         if (uctValue > bestValue) {
    //             bestValue = uctValue;
    //             bestChild = child;
    //         }
    //     }
    //     node = bestChild;
    // }
    while(node->expandable.empty())
    {
        if(node->parent && (isTie(N, node->top)
            ||(node->player&&machineWin(node->x, node->y, M, N, node->board))
            ||(!node->player&&userWin(node->x, node->y, M, N, node->board))))
                return node;
        node = getBestChild(node, 0.7);
    }
    return expand(node);
}

Node* MCTS::getBestChild(Node *node, double factor) {
    double bestValue = -1.0;
    Node *bestChild = nullptr;
    for (auto child : node->children) {
        if(child)
        {
            double uctValue = (node->player?-1:1) * (double)(child->wins) / child->visits +
                                factor * std::sqrt(2 * std::log(node->visits) / child->visits);
            if (uctValue > bestValue) {
                bestValue = uctValue;
                bestChild = child;
            }
        }
    }
    return bestChild;
}

Node* MCTS::expand(Node *node) {
    int rnd = std::rand() % node->expandable.size();
    int y = node->expandable[rnd];
    int x = node->top[y] - 1;
    Node* newnode = new Node(x, y, node, M, N, node->board, node->top, 0, !node->player);
    newnode->board[x][y] = node->player + 1;
    newnode->top[y]--;
    if(this->noX == x - 1 && this->noY == y) newnode->top[y]--;
    node->children[y] = newnode;
    node->expandable.erase(node->expandable.begin() + rnd);
    return node->children[y];
}
//     std::vector<Node *> validMoves = getValidMoves(node);
//     if (validMoves.empty()) return node;
//     Node *newNode = validMoves[std::rand() % validMoves.size()];
//     node->children.push_back(newNode);
//     return newNode;
// }

int MCTS::simulate(Node *node) {
    int win = getWin(node);
    if(win != -2)   
        return win;
    Node* simNode = new Node(node->x, node->y, nullptr, M, N, node->board, node->top, 0, node->player);

    while(win == -2)
    {
        simNode->player = !simNode->player;
        int y;
        do
        {
            y = rand() % N;
        } while (simNode->top[y] == 0);
        int x = simNode->top[y] - 1;
        simNode->board[x][y] = simNode->player? 2 : 1;
        simNode->top[y]--;
        if(this->noX == x - 1 && this->noY == y) simNode->top[y]--;
        win = getWin(simNode);
    }
    delete simNode;
    return win;
}

void MCTS::backpropagate(Node *node, int win) {
    while (node != nullptr) {
        node->visits++;
        node->wins += win;
        node = node->parent;
    }
}

// std::vector<Node *> MCTS::getValidMoves(Node *node) {
//     std::vector<Node *> validMoves;
//     for (int j = 0; j < N; j++) {
//         if (top[j] > 0 && !(top[j] - 1 == noX && j == noY)) {
//             validMoves.push_back(new Node(top[j] - 1, j, node));
//         }
//     }
//     return validMoves;
// }


int MCTS::getWin(Node *node) {
    // 根据终局节点确定获胜方
    // int x = node->x;
    // int y = node->y;
    
    if (node->player && userWin(node->x, node->y, M, N, node->board)) {
        return 1; // 用户胜
    }
    if (!node->player && machineWin(node->x, node->y, M, N, node->board)) {
        return -1; // 机器胜
    }
    if (isTie(N, node->top)) {
        return 0; // 平局
    }
    return -2; // 游戏未结束
}
