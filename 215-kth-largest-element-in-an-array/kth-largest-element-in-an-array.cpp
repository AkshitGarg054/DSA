// TC with max heap: 
// 1. We firstly insert all elements into max heap which takes O(n) TC.
// 2. Then we pop (k - 1) elements from maxheap which takes k*log(n) because each element will take log(n) for deletion.
// 3. So, total TC = O(n) + k*log(n)
// TC with min heap:
// 1. The size of the PQ is fixed as k.
// 2. and we try to insert n elements in the pq of size k, so TC = n*log(k)

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        priority_queue<int, vector<int>, greater<>> pq; // min heap

        for(int i = 0; i < n; i++) {
            int ele = nums[i];
            pq.push(ele);
            if(pq.size() > k) pq.pop();
        }

        return pq.top();
    }
};