class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> indegree;
        for (auto& edge : pairs) {
            graph[edge[0]].push_back(edge[1]);
            ++indegree[edge[1]];
        }

        int start = pairs[0][0];
        for (auto& [node, adjacency] : graph) {
            if (int(adjacency.size()) - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> stack;
        stack.reserve(pairs.size() + 1);
        stack.push_back(start);

        vector<vector<int>> answer;
        answer.reserve(pairs.size());

        while (!stack.empty()) {
            int current = stack.back();
            auto& adjacency = graph[current];

            if (!adjacency.empty()) {
                int next = adjacency.back();
                adjacency.pop_back();
                stack.push_back(next);
            } else {
                stack.pop_back();
                if (!stack.empty()) {
                    answer.push_back({stack.back(), current});
                }
            }
        }

        reverse(answer.begin(), answer.end());
        return answer;
    }
};
