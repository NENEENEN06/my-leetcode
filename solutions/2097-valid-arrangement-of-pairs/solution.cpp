class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> outgoingEdges;
        unordered_map<int, int> inDegree;
        for (auto& edge : pairs) {
            outgoingEdges[edge[0]].push_back(edge[1]);
            ++inDegree[edge[1]];
        }

        int startNode = pairs[0][0];
        for (auto& [node, neighbors] : outgoingEdges) {
            if (int(neighbors.size()) - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<int> nodeStack;
        nodeStack.reserve(pairs.size() + 1);
        nodeStack.push_back(startNode);

        vector<vector<int>> arrangement;
        arrangement.reserve(pairs.size());

        while (!nodeStack.empty()) {
            int currentNode = nodeStack.back();
            auto& neighbors = outgoingEdges[currentNode];

            if (!neighbors.empty()) {
                int nextNode = neighbors.back();
                neighbors.pop_back();
                nodeStack.push_back(nextNode);
            } else {
                nodeStack.pop_back();
                if (!nodeStack.empty()) {
                    arrangement.push_back({nodeStack.back(), currentNode});
                }
            }
        }

        reverse(arrangement.begin(), arrangement.end());
        return arrangement;
    }
};
