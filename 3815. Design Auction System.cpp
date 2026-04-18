#include <iostream>
#include <unordered_map>
#include <set>
using namespace std;

class AuctionSystem {
private:
    // itemId → (userId → bid)
    unordered_map<int, unordered_map<int, int>> bids;

    // itemId → set ordenado (bid, userId)
    unordered_map<int, set<pair<int,int>>> order;

public:
    AuctionSystem() {}

    void addBid(int userId, int itemId, int bidAmount) {
        // Si ya existe, eliminar el anterior
        if (bids[itemId].count(userId)) {
            int oldBid = bids[itemId][userId];
            order[itemId].erase(make_pair(oldBid, userId));
        }

        bids[itemId][userId] = bidAmount;
        order[itemId].insert(make_pair(bidAmount, userId));
    }

    void updateBid(int userId, int itemId, int newAmount) {
        int oldBid = bids[itemId][userId];
        order[itemId].erase(make_pair(oldBid, userId));

        bids[itemId][userId] = newAmount;
        order[itemId].insert(make_pair(newAmount, userId));
    }

    void removeBid(int userId, int itemId) {
        int oldBid = bids[itemId][userId];
        order[itemId].erase(make_pair(oldBid, userId));
        bids[itemId].erase(userId);
    }

    int getHighestBidder(int itemId) {
        if (order[itemId].empty()) return -1;

        // Último elemento = mayor bid
        set<pair<int,int>>::iterator it = order[itemId].end();
        it--;

        return it->second; // userId
    }
};

int main() {
    AuctionSystem a;

    a.addBid(1, 101, 50);
    a.addBid(2, 101, 70);
    a.addBid(3, 101, 70); // empate

    cout << a.getHighestBidder(101) << endl; // debe dar 3 (mayor userId)

    a.updateBid(1, 101, 80);

    cout << a.getHighestBidder(101) << endl; // debe dar 1

    a.removeBid(1, 101);

    cout << a.getHighestBidder(101) << endl; // debe dar 3

    return 0;
}