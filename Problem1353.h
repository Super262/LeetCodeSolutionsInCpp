//
// Created by Fengwei Zhang on 12/4/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM1353_H
#define LEETCODESOLUTIONSINCPP_PROBLEM1353_H

#include <vector>
#include <algorithm>

using namespace std;

/*
LeetCode 1353 - Maximum Number of Events That Can Be Attended

区间贪心 + 并查集。

问题转换：
    给尽可能多的区间分配一个互不相同的整数点，
    每个点必须位于对应区间内。

贪心策略：
    1. 按区间右端点从小到大排序。
    2. 对每个区间 [start, end]，
       选择最靠左的、尚未被占用的日期。

优化：
    暴力寻找未占用日期需要 O(U)，容易 TLE。

    利用并查集维护后继元素：

        find(start):
            返回 >= start 的第一个可用日期。

        day = find(start)

        if (day <= end):
            ++answer
            parent[day] = find(day + 1)

    利用路径压缩快速跳过已被占用的日期。

与 LeetCode 2589 对比：

    2589：
        时间点可以复用。
        尽可能靠右选点，增加后续复用机会。

    1353：
        时间点不能复用。
        尽可能靠左选点，为后续会议保留日期。

核心：
    优先满足最早结束的区间，
    根据资源是否可以复用，决定选点方向。
*/

class Problem1353
{
public:
    int maxEvents(vector<vector<int>>& events)
    {
        sort(events.begin(), events.end(),
             [](const auto &a, const auto &b)
             {
                 return a[1] < b[1];
             });

        const int max_day = events.back()[1];
        int *parent = (int *)malloc((max_day + 2) * sizeof(int));
        int answer = 0;

        /*
         * max_day + 1 作为哨兵，
         * 表示已经没有可用日期。
         */
        for (int i = 0; i <= max_day + 1; ++i)
            parent[i] = i;

        for (const auto &e : events)
        {
            /*
             * 寻找 >= start 的第一个可用日期。
             */
            int day = findRoot(e[0], parent);

            if (day > e[1])
                continue;

            ++answer;

            /*
             * 占用 day，将其指向下一个可用日期。
             */
            parent[day] = findRoot(day + 1, parent);
        }

        free(parent);
        return answer;
    }

private:
    int findRoot(int x, int *parent)
    {
        int root = x;

        /* 第一步：寻找根节点 */
        while (root != parent[root])
            root = parent[root];

        /* 第二步：完整路径压缩 */
        while (x != root)
        {
            int p = parent[x];
            parent[x] = root;
            x = p;
        }

        return root;
    }
};

#endif // LEETCODESOLUTIONSINCPP_PROBLEM1353_H