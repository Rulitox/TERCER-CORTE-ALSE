#include <iostream>
#include <unordered_map>
using namespace std;

class UndergroundSystem {
private:
    unordered_map<int, pair<string, int>> checkInMap;
    unordered_map<string, pair<int, int>> travelData;

public:
    UndergroundSystem() {}

    void checkIn(int id, string stationName, int t) {
        checkInMap[id] = {stationName, t};
    }

    void checkOut(int id, string stationName, int t) {
        auto data = checkInMap[id];
        string startStation = data.first;
        int startTime = data.second;

        checkInMap.erase(id);

        string route = startStation + "-" + stationName;
        int travelTime = t - startTime;

        travelData[route].first += travelTime;
        travelData[route].second += 1;
    }

    double getAverageTime(string startStation, string endStation) {
        string route = startStation + "-" + endStation;
        auto data = travelData[route];

        return (double)data.first / data.second;
    }
};

int main() {
    UndergroundSystem u;

    u.checkIn(1, "A", 3);
    u.checkOut(1, "B", 8);

    cout << u.getAverageTime("A", "B") << endl; // 5

    return 0;
}