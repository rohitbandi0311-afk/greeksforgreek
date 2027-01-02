class Solution {
public:
    long long countAtMost(const vector<int>& arr, int bound) {
        long long total = 0;
        long long runLen = 0;
        for (int x : arr) {
            if (x <= bound) {
                runLen++;
                total += runLen;
            } else {
                runLen = 0;
            }
        }
        return total;
    }

    int countSubarrays(vector<int>& arr, int l, int r) {
        return static_cast<int>(countAtMost(arr, r) - countAtMost(arr, l - 1));
    }
};