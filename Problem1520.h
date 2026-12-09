//
// Created by Fengwei Zhang on 12/8/26.
//

#ifndef LEETCODESOLUTIONSINCPP_PROBLEM1520_H
#define LEETCODESOLUTIONSINCPP_PROBLEM1520_H

#include <vector>
#include <string>
#include <cstring>
#include <algorithm>

using namespace std;

class Problem1520
{
public:
    vector<string> maxNumOfSubstrings(const string &s)
    {
        const int n = (int)s.size();

        int first[26];
        int last[26];

        memset(first, -1, sizeof(first));
        memset(last, -1, sizeof(last));

        for (int i = 0, c; i < n; ++i)
        {
            c = s[i] - 'a';

            if (first[c] == -1)
                first[c] = i;

            last[c] = i;
        }

        vector<string> answer;

        /*
         * 从左向右枚举右端点，
         * 天然满足区间贪心的右端点升序要求。
         */
        for (int r = 0, boundary = 0; r < n; ++r)
        {
            /*
             * 合法区间的右端点必须是
             * 某个字符最后一次出现的位置。
             */
            if (r != last[s[r] - 'a'])
                continue;

            int l = r;

            /*
             * 固定右端点 r，动态向左扩展，
             * 寻找以 r 结尾的最短合法区间。
             */
            for (int i = r, c; i >= l; --i)
            {
                c = s[i] - 'a';

                /*
                 * 无法完整包含字符 c，
                 * 或者与之前的区间产生重叠。
                 */
                if (last[c] > r ||
                    first[c] < boundary)
                {
                    l = -1;
                    break;
                }

                l = min(l, first[c]);
            }

            if (l < 0)
                continue;

            /*
             * 贪心：立即选择最早结束的合法区间。
             */
            answer.emplace_back(s.substr(l, r - l + 1));

            boundary = r + 1;
        }

        return answer;
    }
};
#endif // LEETCODESOLUTIONSINCPP_PROBLEM1520_H