class Solution {
public:
    int minimumTimeRequired(vector<int>& jobs, int k) {
        // Sort descending to assign the largest jobs first and trigger pruning early
        sort(jobs.begin(), jobs.end(), greater<int>());
        vector<int> workerTime(k, 0);
        int ans = accumulate(jobs.begin(), jobs.end(), 0);
        
        dfs(0, jobs, workerTime, ans);
        return ans;
    }

private:
    void dfs(int idx, vector<int>& jobs, vector<int>& workerTime, int& ans) {
        if (idx == jobs.size()) {
            ans = min(ans, *max_element(workerTime.begin(), workerTime.end()));
            return;
        }

        for (int j = 0; j < workerTime.size(); j++) {
            // Pruning 1: Skip if assigning this job already reaches or beats the best answer
            if (workerTime[j] + jobs[idx] >= ans) continue;

            // Pruning 2: Skip duplicate worker workloads to avoid symmetric branches
            if (j > 0 && workerTime[j] == workerTime[j - 1]) continue;

            workerTime[j] += jobs[idx];
            dfs(idx + 1, jobs, workerTime, ans);
            workerTime[j] -= jobs[idx];

            // Pruning 3: If this worker was empty, all remaining workers are also empty
            if (workerTime[j] == 0) break;
        }
    }
};

