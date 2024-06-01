#ifndef NODE_H
#define NODE_H

#include <vector>
#include "Judge.h"
#include <iostream>
#include <unistd.h>

struct Node {
    int x, y; // 落子点
    int wins, visits;
    Node *parent;
    std::vector<Node *> children;
    std::vector<int> expandable;
    int M, N;
    int **board;
    int *top;
    bool expanded;
    bool player;

    // Node(){}
    Node(int _x, int _y, Node *_parent, int _M, int _N,
          int **_board, const int *_top, bool _expanded, bool _player) :
        x(_x), y(_y), parent(_parent), M(_M), N(_N), expanded(_expanded), player(_player)
        //, children(N), expandable(N) {
        {
            // 复制board和top, board为M*N, top为N
            board = new int *[M];
            for (int i = 0; i < M; i++)
            {
                board[i] = new int[N];
                for (int j = 0; j < N; j++)
                {
                    board[i][j] = _board[i][j];
                }
            }
            top = new int[N];
            for (int i = 0; i < N; i++)
            {
                top[i] = _top[i];
            }
            // 将children初始化为N个空指针, expandable初始化为N个自然数
            for (int i = 0; i < N; i++)
            {
                children.push_back(nullptr);
                expandable.push_back(i);
            }
        }

    ~Node() {
        for (int i = 0; i < M; i++)
        {
            delete[] board[i];
        }
        delete[] board;
        delete[] top;
        for (int i = 0; i < N; i++)
        {
            if(children[i] != nullptr)
                delete children[i];
        }
        children.clear();
        expandable.clear();
    }

    int mustMove() {
        int nextX, nextY;
        // std::cout << "into mustMove" << std::endl;sleep(2);
        for(nextY = 0; nextY < N; nextY++)
        {
            if(top[nextY] > 0)
            {
                nextX = top[nextY] - 1;
                board[nextX][nextY] = 1;
                if(userWin(nextX, nextY, M, N, board))
                {
                    board[nextX][nextY] = 0;
                    return nextY;
                }
                board[nextX][nextY] = 2;
                if(machineWin(nextX, nextY, M, N, board))
                {
                    board[nextX][nextY] = 0;
                    return nextY;
                }
                board[nextX][nextY] = 0;
            }
        }
        return -1;

    }
};

#endif // NODE_H
