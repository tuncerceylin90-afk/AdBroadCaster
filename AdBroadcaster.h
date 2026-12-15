#ifndef AD_BROADCASTER_H
#define AD_BROADCASTER_H

#include <string>

// Node structure representing a single advertisement in the cyclic schedule
struct Ad
{
    std::string title;
    int duration;
    int remainingCycles;
    Ad* next;
    // Initializes an advertisement node with given parameters and a null next pointer
    Ad(const std::string& t, int d, int c) :
        title(t), duration(d), remainingCycles(c), next(nullptr)
    {
    }
};
// Manages advertisements using a singly circular linked list with head and tail pointers
class AdBroadcaster
{
private:
    Ad* head;
    Ad* tail;
    int count;
    // Helper that unlinks and deletes the node immediately following 'prev'
    void unlinkAfter(Ad* prev);
    Ad* createAd(const std::string& title, int duration, int cycles);

public:
    AdBroadcaster();
    ~AdBroadcaster();
    // Copy operations are disabled to prevent shallow copies of raw linked-list pointers
    AdBroadcaster(const AdBroadcaster&) = delete;
    AdBroadcaster& operator=(const AdBroadcaster&) = delete;

    bool insertAtEnd(const std::string& title, int duration, int cycles);
    bool insertAtBeginning(const std::string& title, int duration, int cycles);
    bool removeByTitle(const std::string& title);
    int removeExpired();
    void broadcast(int rounds);
    int totalCyclesDuration() const;
    void printActiveAds() const;
};
#endif