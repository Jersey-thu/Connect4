# Connect 4 AI Report

## 对抗数据

## 算法框架

算法的基本思想为蒙特卡洛树搜索（MCTS），其基本流程为：
选择(select) - 扩展(expand) - 模拟(simulate) - 回传(backpropagate)，并重复此步骤进行多次迭代，选择根节点的最佳孩子作为下一步棋的落点。

在选择可落子点的策略上，采用UCB1算法，根据UCB1选择信心上限值最大的节点。UCB1的计算公式为：
$$I_j = \bar{X_j} + c\sqrt{\frac{2\ln(n)}{T_j(n)}}$$

将UCB1算法应用于蒙特卡洛树搜索中，构成信心上限树算法（UCT），根据课件，其伪代码为：
```
    function UctSearch(s0)
        以状态s0创建根节点v0;
        while 尚未用完计算时长 do:
            vl = TreePolicy(v0);
            △ = DefaultPolicy(s(vl));
            Backup(vl，△);
        end while
        return a(BestChild(v0，0));
```
其中，TreePolicy对应选择(select)和扩展(expand)步骤，DefaultPolicy对应模拟(simulate)步骤，Backup对应回传(backpropagate)步骤。

## 策略说明

本次算法实现的主函数为：
```cpp
Node* MCTS::run(float seconds) {
    clock_t start = clock();

    int y = root->mustMove();
    if (y != -1) {
        int x = root->top[y] - 1;
        root->board[x][y] = root->player + 1;
        root->top[y]--;
        if(this->noX == x - 1 && this->noY == y) root->top[y]--;
        root->children[y] = new Node(x, y, root, M, N, root->board, root->top, !root->player);
        return root->children[y];
    }

    int cnt=0;
    while (true) {
        cnt++;
        if((clock() - start) >= seconds * CLOCKS_PER_SEC)
        {
            break;
        }
        Node *child = select(root);
        int win = simulate(child);
        backpropagate(child, win);

    }

    return getBestChild(this->root, 0.0);
}
```