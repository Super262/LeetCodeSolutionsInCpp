//
// Created by Fengwei Zhang on 12/5/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM2472_H
#define LEETCODESOLUTIONSINCPP_PROBLEM2472_H

#include <vector>
#include <unordered_map>

using namespace std;

/*
LeetCode 2472 - Maximum Number of Non-overlapping
                Palindrome Substrings

区间贪心 + 回文判断。

本质：
    将长度 >= k 的回文子串视为合法区间，
    求最大不相交区间数量（类似 AcWing 908）。

--------------------------------------------------

关键优化：只考虑长度 k 和 k+1 的回文串。

    任意长度 >= k+2 的回文串，
    去掉首尾字符后仍然是合法回文串。

    不断缩短，最终一定能得到长度为 k 或 k+1
    的回文串。

    用更短的回文串替换原回文串，
    不会减少区间数量，也不会引入新的重叠。

--------------------------------------------------

贪心策略：

    从左向右枚举右端点 r，
    只检查两个候选区间：

        [r-k+1, r]   // 长度 k
        [r-k,   r]   // 长度 k+1

    一旦找到合法且不重叠的回文串，
    立即选择，并更新：

        ++answer;
        boundary = r + 1;

    因为每次选择的都是最早结束的合法区间，
    所以可以通过交换论证证明最优性。

--------------------------------------------------

复杂度：

    双指针判断回文：
        时间 O(n*k)
        空间 O(1)

潜在优化：

    使用 Manacher 预处理回文半径，
    将单次回文判断从 O(k) 降至 O(1)。

        时间 O(n)
        空间 O(n)

--------------------------------------------------

与 LeetCode 1546 的关系：

    两道题使用完全相同的区间贪心策略，
    区别仅在于如何快速发现合法区间。

    1546：
        前缀和 + 哈希表。

    2472：
        回文长度限制 + 双指针 / Manacher。
*/

class Problem2472
{
public:
    int maxPalindromes(const string &s, int k)
    {
        int answer = 0;
        int boundary = 0;
        const int n = (int)s.size();

        /*
         * 从左向右枚举回文串的右端点。
         * 只需要检查长度为 k 和 k+1 的子串。
         */
        for (int r = k - 1; r < n; ++r)
        {
            int l = r - k + 1;

            /*
             * 检查长度为 k 和 k+1 的回文串。
             */
            if (isPalindrome(s, l, r) ||
                (l - 1 >= boundary && isPalindrome(s, l - 1, r)))
            {
                /*
                 * 贪心：
                 * 立即选择最早结束的合法回文串。
                 */
                ++answer;

                /*
                 * 后续回文串不能与当前回文串重叠。
                 */
                boundary = r + 1;

                /*
                 * 更新后续候选字符串的终点（r）
                 */
                r = boundary + k - 2;
            }
        }

        return answer;
    }
private:
    bool isPalindrome(const string &s, int l, int r)
    {
        while (l < r)
        {
            if (s[l] != s[r])
                return false;
            
            ++l;
            --r;
        }

        return true;
    }
};
#endif // LEETCODESOLUTIONSINCPP_PROBLEM2472_H