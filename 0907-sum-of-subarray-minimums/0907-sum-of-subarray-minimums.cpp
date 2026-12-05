class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        vector<int> left(n), right(n);
        stack<int> st;

        // 1. Distance to previous strictly smaller element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }
            left[i] = st.empty() ? (i + 1) : (i - st.top());
            st.push(i);
        }

        // Clear stack for the next pass
        while (!st.empty()) st.pop();

        // 2. Distance to next smaller or equal element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }
            right[i] = st.empty() ? (n - i) : (st.top() - i);
            st.push(i);
        }

        // 3. Calculate total sum
        long long totalSum = 0;
        int mod = 1e9 + 7;

        for (int i = 0; i < n; i++) {
            long long count = (long long)left[i] * right[i];
            totalSum = (totalSum + arr[i] * count) % mod;
        }

        return totalSum;
    }
};
