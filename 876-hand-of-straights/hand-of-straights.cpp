// Approach: Min Heap + Hash Map
// 1. Store the frequency of each card in an unordered_map.
// 2. Insert all unique card values into a Min Heap.
// 3. If hand.size() % groupSize != 0, return false.
// 4. While the heap is not empty:
//    - Take the smallest card (pq.top()).
//    - Try to form a group of groupSize consecutive cards starting from it.
//    - For every card from smallest to smallest + groupSize - 1:
//      - Check whether its frequency is greater than 0.
//      - If not, return false.
//      - Otherwise, decrease its frequency.
//    - Remove elements from the heap when their frequency becomes 0.
// 5. If all cards are grouped successfully, return true.

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        int n = hand.size();
        int k = groupSize;
        if(n % k != 0) return false;

        unordered_map<int, int> mp;
        priority_queue<int, vector<int>, greater<>> pq;
        
        for(auto &ele: hand) {
            if(mp[ele] == 0) pq.push(ele);
            mp[ele]++;
        }

        while(!pq.empty()) {
            int smallest = pq.top();

            for(int x = smallest; x < smallest + k; x++) {
                if(mp[x] == 0) return false;
                mp[x]--;
                if(mp[x] == 0) {
                    if(pq.empty() || x != pq.top()) return false;
                    pq.pop();
                }
            } 
        }

        return true;
    }
};