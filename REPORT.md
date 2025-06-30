# Connect 4 AI Report

## 对抗数据

在Saiblo平台与偶数号AI进行批量测试的结果如下：

https://www.saiblo.net/batch/63443/

![1717461339292](image/REPORT/1717461339292.png)

## 算法框架

算法的基本思想为蒙特卡洛树搜索（MCTS），其基本流程为：
选择(select) - 扩展(expand) - 模拟(simulate) - 回传(backpropagate)，并重复此步骤进行大量迭代，选择根节点的最佳孩子作为下一步棋的落点。

在选择可落子点的策略上，采用UCB1算法，根据UCB1选择信心上限值最大的节点。UCB1的计算公式为：

$$
I_j = \bar{X_j} + c\sqrt{\frac{2\ln(n)}{T_j(n)}}
$$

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

其中，`TreePolicy`对应选择(select)和扩展(expand)步骤，`DefaultPolicy`对应模拟(simulate)步骤，`Backup`对应回传(backpropagate)步骤。

## 策略说明

### `run()`

该函数是整个算法的入口，传入计算时间seconds参数（选择2.0s，总运行时间约为2.5s-2.6s），在该时间内进行模拟，并返回最佳子节点。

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

### `mustMove()`

该函数用于在执行模拟循环前判断是否存在必胜点。若存在己方必胜点，则直接落子并返回该子节点；若存在对方必胜点，则必须抢占该位置，且己方必胜点优先于对方必胜点。若不存在必胜点，则返回-1.

从实际表现来看，该特判操作并没有明显提升胜率，因为当模拟次数足够多时，算法能够自行判断必胜点并落子。但该步骤是有用的，因为它无需进入循环，在存在必胜点的情况下可以立即落子，节省计算时间。

限于篇幅原因，不展示该算法的实现细节。

### `select()`

对应伪代码中的 `TreePolicy`步骤，该函数用于选择（模拟）下一步落子的节点。

```cpp
Node* MCTS::select(Node *node) {
    while(!node->parent || getWin(node)==-2)
    {
        if(node->expandable_num > 0)
            return expand(node);
        else
            node = getBestChild(node, 0.7);
    }
    return node;
}
```

select过程的逻辑是，若该步骤已经能够确定胜负，则直接返回该节点；否则，若该节点可以扩展，则扩展该节点并返回扩展得到的子节点，**若同时满足“确定胜负”和“可以扩展”，必须优先为直接返回该节点**（因为确定胜负之后的扩展无意义，交换优先级将大幅降低胜率）；否则，选择该节点的最佳孩子，重新循环判断。

`!node->parent`用于判断是否为根节点，因为根节点不可能确定胜负，可以减少一次 `getWin()`的调用，但并不是必须的。

### `simulate()`

对应伪代码中的 `DefaultPolicy`步骤，该函数用于模拟后续落子，直到确定结果（到达叶节点）。

```cpp
int MCTS::simulate(Node *node) {
    int win = getWin(node);
    if(win != -2)   
        return win;

    bool player = node->player;
    int **board = new int *[M];
    for (int i = 0; i < M; i++)
    {
        board[i] = new int[N];
        for (int j = 0; j < N; j++)
        {
            board[i][j] = node->board[i][j];
        }
    }
    int *top = new int[N];
    for (int i = 0; i < N; i++)
    {
        top[i] = node->top[i];
    }
    while(win == -2)
    {
        player = !player;
        int y;
        do
        {
            y = rand() % N;
        } while (top[y] == 0);
        int x = top[y] - 1;
        board[x][y] = player? 2 : 1;
        top[y]--;
        if(this->noX == x - 1 && this->noY == y) top[y]--;
        win = getWin(player, x, y, board, top);
    }
    for (int i = 0; i < M; i++)
    {
        delete[] board[i];
    }
    delete[] board;
    delete[] top;
    return win;
}
```

通过对 `player`取反依次交替落子，直到能够确定胜负。在 `simulate`过程中并不新建节点（虽然过程类似），而是复制一份 `board`和 `top`，在此基础上连续修改，作为连续落子的模拟，并在模拟结束后释放内存。

### `getWin()`

该函数用于判断当前节点是否已经结束或确定胜负，并返回胜负的权重（通过调用 `Judge.h`接口），为了调用方便，实现了两个重载，以其中一个为例。

```cpp
int MCTS::getWin(Node *node) {
    // 根据终局节点确定获胜方
    if (node->player && machineWin(node->x, node->y, M, N, node->board)) {
        return 1; // 己方胜
    }
    if (!node->player && userWin(node->x, node->y, M, N, node->board)) {
        return -1; // 对方胜
    }
    if (isTie(N, node->top)) {
        return 0; // 平局
    }
    return -2; // 游戏未结束
}
```

### `expand()`

```cpp
Node* MCTS::expand(Node *node) {
    if(node->expandable_num == 0)
        return node;
    int rnd = std::rand() % node->expandable_num;
    int y = node->expandable[rnd];
    int x = node->top[y] - 1;
    int **board = new int *[M];
    for (int i = 0; i < M; i++)
    {
        board[i] = new int[N];
        for (int j = 0; j < N; j++)
        {
            board[i][j] = node->board[i][j];
        }
    }
    int *top = new int[N];
    for (int i = 0; i < N; i++)
    {
        top[i] = node->top[i];
    }
    board[x][y] = (!node->player) + 1;
    top[y]--;
    if(this->noX == x - 1 && this->noY == y) top[y]--;

    node->children[y] = new Node(x, y, node, M, N, board, top, !node->player);

    std::swap(node->expandable[rnd], node->expandable[--node->expandable_num]);
    for (int i = 0; i < M; i++)
    {
        delete[] board[i];
    }
    delete[] board;
    delete[] top;
    return node->children[y];
}
```

expand用于扩展当前节点，从 `expandable`数组中随机选择一个子节点扩展，计入当前节点的 `children`。

需要注意的是，由于**构造 `Node`时 `expandable`的创建依赖于 `top`**，因此需要将更新后的 `top`传入 `Node`的构造函数中，而不可先构造后修改 `top`，因此只能复制一份临时的 `top`再删除，但这带来了额外的内存和时间开销。

另外，采用 `vector<int>`实现 `expandable`能使得算法更简洁，但运行速度可能略慢于手动开辟数组。

### `backpropagate()`

```cpp
void MCTS::backpropagate(Node *node, int win) {
    while (node != nullptr) {
        node->visits++;
        node->wins += win;
        node = node->parent;
    }
}
```

backpropagate用于回传模拟结果，从确定结果的叶子节点开始回溯，将模拟结果反向传播到父节点，依次更新父节点的访问次数和获胜收益(-1,0,1)。

### `getBestChild()`

getBestChild通过UCB1公式，选择最佳子节点进行探索。

```cpp
Node* MCTS::getBestChild(Node *node, double factor) {
    double bestValue = -1*__DBL_MAX__;
    Node *bestChild = node;
    for (int i = 0; i < N; i++) {
        auto child = node->children[i];
        if(child)
        {
            double uctValue = (node->player?-1:1) * (double)(child->wins) / child->visits +
                        factor * std::sqrt(2 * std::log((double)node->visits) / child->visits);
            if (uctValue > bestValue) {
                bestValue = uctValue;
                bestChild = child;
            }
        }
    }
    return bestChild;
}
```

getBestChild的调用时机有2个，其一是在 `select()`中，用于搜索树扩展阶段，在不可扩展时选择下一步落子的节点，包含探索项，系数选择为0.7；其二是在 `run()`中，用于循环结束后的最终选择阶段，系数为0.0，仅根据平均收益选择根节点的最佳子节点作为返回值 `bestMove`。

## 算法优势

### 高效的搜索与决策框架

采用蒙特卡洛树搜索（MCTS）作为核心算法，其强大之处在于能够在有限的计算资源下，通过随机模拟和统计分析找到最优解。MCTS通过选择（select）、扩展（expand）、模拟（simulate）和回传（backpropagate）四个步骤，在不断迭代中构建出一棵搜索树，并利用该树进行高效决策。在实际应用中，即使搜索空间巨大，MCTS也能通过优先探索潜在有利的分支，显著提升搜索效率。

### 探索与利用平衡

在MCTS中引入UCB1算法，通过计算信心上限值（UCB值）动态调整探索与利用的平衡。通过调整参数进行多次批量测试，分别选择factor为1.414，1.0，0.7，0.55，胜率分别为92%，92%，94%，92%。考虑到棋局的随机性，在尝试的值域内，参数对胜率的影响并不明显。最终选择了0.7作为系数，以探索更多的分支，并利用已知的优良路径，提升决策质量。这样的设计使得算法在不同阶段均能有效应对复杂局面。

### 特判机制提升计算效率

mustMove()函数通过判断是否存在必胜点，提前决策无需进入模拟循环。这一特判机制在存在必胜点的情况下能显著减少计算时间，可以快速做出最优决策，避免不必要的计算，提升整体效率。

### 灵活的节点扩展策略

在expand()和simulate()中，随机选择可扩展的列进行尝试，避免了传统贪心策略可能陷入局部最优解的弊端。同时，通过更新expandable数组，使得每次扩展都能在未探索的节点中进行，确保搜索树的广度和深度。
