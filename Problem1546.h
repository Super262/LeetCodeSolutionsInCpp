//
// Created by Fengwei Zhang on 12/5/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM1546_H
#define LEETCODESOLUTIONSINCPP_PROBLEM1546_H

#include <vector>
#include <unordered_map>

using namespace std;

/*
LeetCode 1546 - Maximum Number of Non-Overlapping Subarrays
                With Sum Equals Target

贪心 + 前缀和 + 哈希表。

本质：
    将所有和为 target 的子数组视为合法区间，
    求最大不相交区间数量（类似 AcWing 908）。

--------------------------------------------------

贪心策略：

    从左向右扫描数组。
    一旦找到和为 target 的子数组，立即选择。

    因为扫描顺序天然按照右端点升序，
    所以每次选择的都是最早结束的合法区间，
    能为后续区间保留最大的选择空间。

--------------------------------------------------

前缀和优化：

    prefix[r + 1] - prefix[l] = target

等价于：

    prefix[l] = prefix[r + 1] - target

使用哈希集合记录历史前缀和。

如果存在：

    seen.count(sum - target)

说明当前存在一个合法子数组。

选择该区间后：

    ++answer;
    sum = 0;
    seen.clear();
    seen.insert(0);

重新开始搜索，保证区间互不重叠。

注意：
    先查询，再插入当前前缀和，避免匹配空子数组。

--------------------------------------------------

潜在优化：

    使用 unordered_map 记录每个全局前缀和
    最后一次出现的位置。

    通过 boundary 限制合法前缀和的位置，
    从而避免反复 clear 哈希表。

--------------------------------------------------

复杂度：

    期望时间 O(n)
    空间 O(n)

核心：

    贪心解决如何选择区间的问题；
    前缀和 + 哈希表解决如何快速发现合法区间的问题。

    无需显式枚举区间，也无需排序。
*/

class Problem1546
{
public:
    int maxNonOverlapping(const vector<int>& nums,
                          int target)
    {
        const int n = (int)nums.size();

        /*
         * last[s]:
         * 前缀和 s 最后一次出现的下标。
         *
         * 使用从 1 开始的前缀和下标。
         */
        unordered_map<int, int> last;
        last.reserve(n + 1);
        last[0] = 0;

        int sum = 0;
        int answer = 0;
        int boundary = 0;

        for (int i = 1; i <= n; ++i)
        {
            sum += nums[i - 1];

            auto it = last.find(sum - target);

            /*
             * 前缀和的位置必须位于 boundary 之后
             * 或恰好等于 boundary，
             * 才能保证子数组互不重叠。
             */
            if (it != last.end() &&
                it->second >= boundary)
            {
                ++answer;

                /*
                 * 选择当前区间，
                 * 更新下一个区间的合法起始边界。
                 */
                boundary = i;
            }

            /*
             * 相同前缀和只需要保留最新位置。
             */
            last[sum] = i;
        }

        return answer;
    }
};
#endif // LEETCODESOLUTIONSINCPP_PROBLEM1546_H