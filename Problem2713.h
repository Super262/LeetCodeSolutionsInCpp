//
// Created by Fengwei Zhang on 11/29/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM2713_H
#define LEETCODESOLUTIONSINCPP_PROBLEM2713_H

#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

/*
LeetCode 2713 - Maximum Strictly Increasing Cells in a Matrix

本质：
    网格上的 DAG 最长路。

与 LeetCode 329 / 2328 的区别：

    329 / 2328：
        每个节点最多连接 4 个相邻节点。

    2713：
        每个节点可以连接同行、同列的任意更大节点。

    如果显式建图，时间复杂度为 O(m * n * (m + n))，
    容易导致 TLE。

--------------------------------------------------

核心优化：省略建图，压缩状态转移。

定义：

    f[x][y] =
        以 mat[x][y] 为终点的最长递增路径长度。

按节点数值从小到大处理，维护：

    rowMax[x]：
        第 x 行已处理节点中的最大 DP 值。

    colMax[y]：
        第 y 列已处理节点中的最大 DP 值。

状态转移：

    f[x][y] = 1 + max(rowMax[x], colMax[y])

从枚举同行、同列所有前驱，
优化为直接查询两个最大值。

单次转移：
    O(m + n) -> O(1)

--------------------------------------------------

关键：相同数值必须批量处理。

因为路径要求严格递增，相同数值不能互相转移。

对于每组相同 value 的节点：

    1. 先计算所有节点的 DP 值。
    2. 再统一更新 rowMax / colMax。

不能边计算边更新，否则会引入非法转移。

--------------------------------------------------

复杂度：

    N = m * n

    排序：
        O(N * log(N))

    DP：
        O(N)

    总时间：
        O(N * log(N))

    空间：
        O(N)

潜在优化：

    利用有限值域，使用桶排序代替比较排序，
    将时间复杂度进一步降低至 O(N + U)。

--------------------------------------------------

核心：

    严格递增关系保证 DAG，
    排序直接提供拓扑顺序，
    行列最大值压缩所有前驱的贡献，
    因此完全不需要显式建图。
*/

class Problem2713
{
private:
    struct Node
    {
        int value;
        int x;
        int y;
        int score;
    };

public:
    int maxIncreasingCells(const vector<vector<int>>& mat)
    {
        const int m = (int)mat.size();
        const int n = (int)mat[0].size();
        const int total = m * n;

        vector<Node> nodes;
        nodes.reserve(total);

        for (int x = 0; x < m; ++x)
        {
            for (int y = 0; y < n; ++y)
                nodes.push_back({mat[x][y], x, y, 0});
        }

        /*
         * 按照节点数值从小到大排序，
         * 得到 DAG 的一个合法拓扑顺序。
         */
        sort(nodes.begin(), nodes.end(),
             [](const Node &a, const Node &b)
             {
                 return a.value < b.value;
             });

        /*
         * rowMax[x]:
         * 第 x 行已处理节点中的最大 DP 值。
         *
         * colMax[y]:
         * 第 y 列已处理节点中的最大 DP 值。
         */
        int *rowMax = (int *)calloc(m, sizeof(int));
        int *colMax = (int *)calloc(n, sizeof(int));

        int answer = 0;

        for (int l = 0, r = 0; l < total; l = r)
        {
            /*
             * 找到所有具有相同 value 的节点。
             *
             * 当前分组范围：[l, r)
             */
            r = l + 1;

            while (r < total &&
                   nodes[r].value == nodes[l].value)
                ++r;

            /*
             * 第一阶段：计算当前分组的 DP。
             *
             * 此时 rowMax / colMax 只包含
             * 数值严格小于当前 value 的节点的贡献。
             *
             * 注意：不能在这里更新 rowMax / colMax。
             */
            for (int i = l; i < r; ++i)
            {
                Node &u = nodes[i];

                u.score = 1 + max(rowMax[u.x],
                                  colMax[u.y]);

                answer = max(answer, u.score);
            }

            /*
             * 第二阶段：统一更新行、列最大值。
             *
             * 防止相同 value 的节点之间
             * 发生不合法的状态转移。
             */
            for (int i = l; i < r; ++i)
            {
                const Node &u = nodes[i];

                rowMax[u.x] = max(rowMax[u.x], u.score);
                colMax[u.y] = max(colMax[u.y], u.score);
            }
        }

        free(rowMax);
        free(colMax);

        return answer;
    }
};

/*
LeetCode 329 / 2328 / 2713 对比

共同点：
    严格递增关系天然构成 DAG。
    按数值从小到大排序，即可获得合法的拓扑顺序。

区别：

    329 / 2328：
        每个节点只与上下左右 4 个相邻节点有关。
        图是稀疏的，边数 E = O(V)。

        使用 Kahn 拓扑排序即可达到 O(m*n)，
        没有必要引入排序开销。

    2713：
        每个节点可以与同行、同列任意更大的节点相连。
        显式建图需要 O(m*n*(m+n))，容易 TLE。

        优化：
            1. 排序代替 Kahn，获得拓扑顺序。
            2. rowMax / colMax 聚合所有合法前驱的贡献。
            3. 相同数值先计算 DP，再统一更新。

        状态转移：
            f[x][y] = 1 + max(rowMax[x], colMax[y])

核心：
    排序思想适用于所有严格单调关系构成的 DAG。

    但能否压缩状态转移，取决于前驱集合的结构。

    2713 的前驱具有整行、整列的聚合性质，
    而 329 / 2328 的前驱具有局部邻接限制。
*/
#endif //LEETCODESOLUTIONSINCPP_PROBLEM2713_H
