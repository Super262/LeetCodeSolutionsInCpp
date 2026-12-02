//
// Created by Fengwei Zhang on 12/2/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM2589_H
#define LEETCODESOLUTIONSINCPP_PROBLEM2589_H

#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/*
LeetCode 2589 - Minimum Time to Complete All Tasks

区间贪心（AcWing 905 区间选点的进阶版本）。

问题转换：
    由于多个任务可以同时运行，
    问题等价于在数轴上选择最少数量的整数点，
    使每个区间 [start, end] 至少包含 duration 个选中的点。

--------------------------------------------------

贪心策略：

1. 按照区间右端点 end 从小到大排序。

   优先满足结束时间最早的任务。

2. 对于每个任务，先统计区间内已经选中的点，
   从 duration 中减去这些点的数量。

3. 如果仍然缺少时间点，
   从 end 向 start 枚举，
   优先选择最靠右的、尚未被选择的点。

--------------------------------------------------

贪心正确性：

    设当前区间的右端点为 e，
    后续区间的右端点一定 >= e。

    如果将当前任务新增的选点 x 向右移动到 y，
    且 x < y <= e：

        当前任务仍然可以使用 y。

        之前的任务已经被满足，不受影响。

        任何能够使用 x 的后续任务，
        也一定能够使用 y。

    因此通过交换论证，
    可以证明尽可能靠右选点不会损害最优性。

--------------------------------------------------

状态维护：

    selected[t]:
        时间点 t 是否已经被选择。

    answer:
        已经选择的不同时间点的数量。

--------------------------------------------------

复杂度：

    n = 任务数量
    U = 时间轴长度

    时间 O(n * log(n) + n * U)
    辅助数组空间 O(U)

潜在优化：

    树状数组：
        快速查询区间内已经选中的点数。

    并查集：
        快速找到最靠右的未选点。

--------------------------------------------------

核心：

    优先满足最早结束的区间，
    同时尽可能推迟新增时间点，
    为后续区间保留最大的复用机会。
*/

class Problem2589
{
public:
    int findMinimumTime(vector<vector<int>> &tasks)
    {
        if (tasks.empty())
            return 0;

        /* 贪心策略 1：优先处理结束时间最早的任务。*/
        sort(tasks.begin(), tasks.end(),
             [&](const vector<int> &a, const vector<int> &b)
             {
                 return a[1] < b[1];
             });

        /* 确定时间点的上界。 */
        int max_time = 0;
        for (const auto &task : tasks)
            max_time = max(max_time, max(task[0], task[1]));

        /* selected[t]: 时间点 t 是否已经开启计算机。*/
        bool *selected = (bool *)calloc(max_time + 1, sizeof(bool));
        int result = 0;

        for (const auto &task : tasks)
        {
            int start = task[0];
            int end = task[1];
            int duration = task[2];

            /* 尽可能复用已经选择的时间点。*/
            for (int j = end; j >= start && duration; --j)
            {
                if (selected[j])
                    --duration;
            }

            /*
             * 贪心策略 2：
             *
             * 如果已有时间点不足以完成当前任务，
             * 从右往左补充尚未选择的时间点，
             * 使后续任务能够尽可能复用这些点。
             */
            for (int j = end; j >= start && duration; --j)
            {
                if (!selected[j])
                {
                    selected[j] = true;
                    --duration;
                    ++result;
                }
            }
        }

        free(selected);
        return result;
    }
};

#endif // LEETCODESOLUTIONSINCPP_PROBLEM2589_H
