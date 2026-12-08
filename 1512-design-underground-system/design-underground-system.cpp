class UndergroundSystem {
public:
    // we need to maintain two maps, something like:
    // Customer ID → (Check-in station, Check-in time)
    // (Start station, End station) → (Total travel time, Number of trips)

    unordered_map<int, pair<string, int>> check_in; // id -> {check-in station, check-in time}
    unordered_map<string, pair<int, int>> travel; // route -> {total travel time, number of trips}

    UndergroundSystem() {
        
    }
    
    void checkIn(int id, string stationName, int t) {
        check_in[id] = {stationName, t};
    }
    
    void checkOut(int id, string stationName, int t) {
        string start_station = check_in[id].first;
        int start_time = check_in[id].second;

        int duration = t - start_time;
        string route = start_station + "->" + stationName;

        travel[route].first += duration;
        travel[route].second++;
    }
    
    double getAverageTime(string startStation, string endStation) {
        string route = startStation + "->" + endStation;
        int total_time = travel[route].first;
        int count = travel[route].second;
        return (double)total_time / count;
    }
};