
class Solution {
public:

    vector<int> topologicalSort(
        vector<vector<int>>& adj,
        vector<int>& indegree,
        int n
    ) {
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> result;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            result.push_back(node);

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (result.size() != n) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to ungrouped items
        int groups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groups++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> groupGraph(groups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(groups, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Build both graphs
        for (int i = 0; i < n; i++) {

            int currentGroup = group[i];

            for (int prev : beforeItems[i]) {

                int previousGroup = group[prev];

                // Item dependency graph
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency graph
                if (previousGroup != currentGroup) {
                    groupGraph[previousGroup].push_back(currentGroup);
                    groupIndegree[currentGroup]++;
                }
            }
        }

        // Step 4: Topological sort groups
        vector<int> sortedGroups = topologicalSort(
            groupGraph,
            groupIndegree,
            groups
        );

        if (sortedGroups.empty()) {
            return {};
        }

        // Step 5: Topological sort items
        vector<int> sortedItems = topologicalSort(
            itemGraph,
            itemIndegree,
            n
        );

        if (sortedItems.empty()) {
            return {};
        }

        // Step 6: Group items according to topological order
        vector<vector<int>> groupItems(groups);

        for (int item : sortedItems) {
            groupItems[group[item]].push_back(item);
        }

        // Step 7: Construct final answer
        vector<int> ans;

        for (int g : sortedGroups) {
            for (int item : groupItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
