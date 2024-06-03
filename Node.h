#ifndef NODE_H
#define NODE_H


#include "Judge.h"
#include <iostream>

struct Node {
    int x, y; // 落子点
    int wins = 0, visits = 0;
    Node *parent;
    Node **children;
    int *expandable;
    int expandable_num = 0;
    int M, N;
    int **board;
    int *top;
    bool player;

    // Node(){}
    Node(int _x, int _y, Node *_parent, int _M, int _N,
          int **_board, const int *_top, bool _player) :
        x(_x), y(_y), parent(_parent), M(_M), N(_N), player(_player)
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
            children = new Node*[N];
            expandable = new int[N];
            for (int i = 0; i < N; i++)
            {
                children[i] = nullptr;
                if(top[i] > 0)
                    expandable[expandable_num++] = i;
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
        delete[] children;
        delete[] expandable;
    }

    int mustMove() {
        int nextX, nextY;
        // std::cout << "into mustMove" << std::endl;sleep(2);
        for(nextY = 0; nextY < N; nextY++)
        {
            if(top[nextY] > 0)
            {
                nextX = top[nextY] - 1;
                if(player)
                {
                    board[nextX][nextY] = 1;
                    if(userWin(nextX, nextY, M, N, board))
                    {
                        board[nextX][nextY] = 0;
                        return nextY;
                    }
                }
                else
                {
                    board[nextX][nextY] = 2;
                    if(machineWin(nextX, nextY, M, N, board))
                    {
                        board[nextX][nextY] = 0;
                        return nextY;
                    }
                }
                board[nextX][nextY] = 0;
            }
        }

        for(nextY = 0; nextY < N; nextY++)
        {
            if(top[nextY] > 0)
            {
                nextX = top[nextY] - 1;
                if(!player)
                {
                    board[nextX][nextY] = 1;
                    if(userWin(nextX, nextY, M, N, board))
                    {
                        board[nextX][nextY] = 0;
                        return nextY;
                    }
                }
                else
                {
                    board[nextX][nextY] = 2;
                    if(machineWin(nextX, nextY, M, N, board))
                    {
                        board[nextX][nextY] = 0;
                        return nextY;
                    }
                }
                board[nextX][nextY] = 0;
            }
        }
        return -1;

    }
};

#endif // NODE_H
