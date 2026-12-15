#include <iostream>
#include <string>
#include "AdBroadcaster.h"

using namespace std;

// Driver routine demonstrating cyclic scheduling, between-round updates, and removal
int main() {
    AdBroadcaster board;

    cout << "DIGITAL BILLBOARD\n";

    // Initial schedule: Winter Sale is inserted at head, so order is:
    // Winter Sale -> Coffee Promo -> Campus Event
    if (board.insertAtEnd("Coffee Promo", 15, 3)) {
        cout << "Added: Coffee Promo\n";
    }
    if (board.insertAtBeginning("Winter Sale", 20, 2)) {
        cout << "Added: Winter Sale\n";
    }
    if (board.insertAtEnd("Campus Event", 10, 1)) {
        cout << "Added: Campus Event\n";
    }

    cout << "\nActive ads:\n";
    board.printActiveAds();

    // Run 2 full broadcast rounds
    cout << "\nBroadcasting 2 rounds:\n";
    board.broadcast(2);

    // Update between broadcast rounds without rebuilding the circular list
    if (board.insertAtEnd("Flash Sale", 5, 2)) {
        cout << "\nAdded between rounds: Flash Sale\n";
    }

    cout << "\nBroadcasting 1 more round:\n";
    board.broadcast(1);

    // Safety check: broadcast() already removes expired ads, so 0 is expected here
    int removedExpired = board.removeExpired();
    cout << "\nExpired ad(s) removed: " << removedExpired << "\n";

    // Remove a specific ad by title between rounds
    if (board.removeByTitle("Flash Sale")) {
        cout << "Removed by title: Flash Sale\n";
    } else {
        cout << "Ad not found: Flash Sale\n";
    }

    cout << "\nRemaining active ads:\n";
    board.printActiveAds();

    return 0;
}