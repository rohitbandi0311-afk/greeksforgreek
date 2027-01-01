class Solution {
  public:
    int minDecreasingSub(vector<int>& A) {
        vector<int> tails; // stores the last element of each strictly decreasing subsequence (sorted ascending)
        for (int x : A) {
            auto it = upper_bound(tails.begin(), tails.end(), x);
            if (it == tails.end()) {
                tails.push_back(x);
            } else {
                *it = x;
            }
        }
        return static_cast<int>(tails.size());
    }
};