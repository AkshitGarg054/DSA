class SnapshotArray {
public:
    vector<vector<pair<int, int>>> arr;
    int snap_id = 0;

    SnapshotArray(int length) {
        arr.resize(length);
    }
    
    void set(int index, int val) {
        arr[index].push_back({snap_id, val});
    }
    
    int snap() {
        return snap_id++; // post increment firstly returns the value and increments it later
    }
    
    int get(int index, int snap_id) {
        int ub = upper_bound(arr[index].begin(), arr[index].end(), make_pair(snap_id, 1e9)) - arr[index].begin();
        int actual = ub - 1;

        if(actual == -1) return 0;
        return arr[index][actual].second;
    }
};