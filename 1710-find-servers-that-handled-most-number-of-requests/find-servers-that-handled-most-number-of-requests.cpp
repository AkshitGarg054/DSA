class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        int n = arrival.size();

        set<int> available; // stores all the avail servers, so that we can always access the required server easily
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // {free_time, server_id}

        for(int i = 0; i < k; i++) available.insert(i);
        vector<int> count(k, 0);

        for(int i = 0; i < n; i++) {
            // firstly check if any busy server became free
            while(!pq.empty() && pq.top().first <= arrival[i]) {
                auto it = pq.top();
                pq.pop();
                available.insert(it.second);
            }

            if(available.empty()) continue; // drop the request because no server is free.

            int required = i % k;

            // find the first available server >= required server
            auto it = available.lower_bound(required);
            if(it == available.end()) it = available.begin(); // wrap around

            int server = *it;
            available.erase(it);

            count[server]++;
            pq.push({arrival[i] + load[i], server});
        }

        int maxi = *max_element(count.begin(), count.end());

        vector<int> ans;
        for(int i = 0; i < count.size(); i++) {
            if(count[i] == maxi) ans.push_back(i);
        }

        return ans;
    }
};