class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        if(n == 1 && hamsters[0] == 'H') return -1;
        if(n == 1 && hamsters[0] == '.') return 0;

        for(int i = 0; i < n; i++) {
    
            if(hamsters[i] == 'H') {
                bool valid = true;
                if(i == 0 && hamsters[i + 1] == 'H') valid = false;
                else if(i == n - 1 && hamsters[i - 1] == 'H') valid = false;
                else if(i - 1 >= 0 && i + 1 < n && hamsters[i - 1] == 'H' && hamsters[i + 1] == 'H') valid = false; 

                if(valid == false) return -1;
            }

        }

        vector<int> buckets(n, 0);
        int count = 0;

        for(int i = 0; i < n; i++) {
            if(hamsters[i] == 'H') {
                // firstly check if there is already a bucket present on left side.
                if(i - 1 >= 0 && buckets[i - 1] == 1) continue;
                else if(i + 1 < n) {
                    buckets[i + 1] = 1;
                    count++;
                }
                else if(i == n - 1) count++; // put the bucket on lef side.
            }
        }

        return count;
    }
};