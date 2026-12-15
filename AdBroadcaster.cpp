#include "AdBroadcaster.h"
#include <iostream>
using namespace std;

// Initializes an empty circular list
AdBroadcaster::AdBroadcaster() : head(nullptr),tail (nullptr),count(0){}

// Breaks the circular link and releases all dynamically allocated Ad nodes
AdBroadcaster::~AdBroadcaster()
{
    if (tail == nullptr)
    {
        cout<<"Billboard shut down. No Ads to release"<<endl;
        return;
    }
    Ad* current = tail -> next;
    tail -> next = nullptr;

    while (current != nullptr)
    {
        Ad* nextAd = current -> next;
        delete current;
        current = nextAd;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
    cout << "Billboard shut down. All ads cleared, memory released."<<endl;
}

// Removes and deallocates the node after 'prev', updating head/tail when needed
void AdBroadcaster:: unlinkAfter(Ad* prev)
{
    if (prev == nullptr || count <= 0)
    {
        return;
    }
    Ad* target = prev -> next;
    if (count == 1 || target == prev)
    {
        head = nullptr;
        tail = nullptr;
    }
    else
    {
        prev -> next = target -> next;
        if (target == head)
        {
            head = target -> next;
        }
        if (target == tail)
        {
            tail = prev;
        }
    }
    delete target;
    --count;
}
// Checks non-empty title, positive duration/cycles, and uniqueness across existing ads
Ad* AdBroadcaster :: createAd(const string& title, int duration, int cycles)
{
    if (title.empty() || duration <= 0 || cycles <= 0)
    {
        return nullptr;
    }
    if (head != nullptr)
    {
        Ad* current = head;
        do
        {
            if (current -> title == title)
            {
                return nullptr;
            }
            current = current -> next;
        } while (current != head);
    }
    return new Ad(title,duration,cycles);
}
// Appends a new advertisement node at the tail of the circular list
bool AdBroadcaster :: insertAtEnd(const string& title,int duration, int cycles)
{
    Ad* newAd = createAd(title,duration,cycles);
    if (newAd == nullptr)
    {
        cout<<"New Ad cannot added.\n"<<endl;
        return false;
    }
    if (head == nullptr || tail == nullptr)
    {
        newAd -> next = newAd;
        head = newAd;
        tail = newAd;
        count = 1;
        return true;
    }
    tail -> next = newAd;
    newAd -> next = head;
    tail = newAd;
    count++;
    return true;
}
// Prepends a new advertisement node at the head while keeping tail linked to head
bool AdBroadcaster :: insertAtBeginning(const string& title, int duration, int cycles)
{
    Ad* newAd = createAd(title,duration,cycles);
    if (newAd == nullptr)
    {
        cout<<"New Ad cannot added.\n"<<endl;
        return false;
    }
    if (head == nullptr || tail == nullptr)
    {
        newAd -> next = newAd;
        head = newAd;
        tail = newAd;
        count = 1;
        return true;
    }
    newAd -> next = head;
    tail-> next = newAd;
    head = newAd;
    count++;
    return true;
}
// Searches the circular list by title and removes the matching advertisement
bool AdBroadcaster :: removeByTitle(const string& title)
{
    if (head == nullptr || tail == nullptr || count <= 0)
    {
        cout<<"No Ads in this list.\n"<<endl;
        return false;
    }
    Ad* prev = tail;
    Ad* current = tail -> next;

    do
    {
        if (current -> title == title)
        {
            unlinkAfter(prev);
            return true;
        }
        prev = current;
        current = current -> next;
    } while (current != tail -> next);

    return false;
}
// Scans all current nodes and deletes those whose remainingCycles <= 0
int AdBroadcaster ::removeExpired()
{
    if (head == nullptr || tail == nullptr || count <= 0)
    {
        return 0;
    }
    int steps = count;
    int removedCount = 0;

    Ad* current = head;
    Ad* prev = tail;

    for (int i = 0; i < steps; i++)
    {
        Ad* nextAd = current -> next;

        bool expired = (current -> remainingCycles <= 0);

        if (expired)
        {
            if (count == 1)
            {
                delete current;
                head = nullptr;
                tail = nullptr;
                count = 0;
                removedCount++;
                break;
            }
            prev -> next = nextAd;
            if (current == head)
            {
                head = nextAd;
            }
            if (current == tail)
            {
                tail = prev;
            }
            delete current;
            count--;
            removedCount++;
        }
        else
        {
            prev = current;
        }
        current = nextAd;
    }
    return removedCount;
}
// Runs 'rounds' broadcast cycles, decrements remainingCycles, and cleans up expired ads
void AdBroadcaster :: broadcast(int rounds)
{
    if (head == nullptr || count <= 0 || rounds <= 0)
    {
        cout<<"No Ads in this list.\n"<<endl;
        return;
    }
    for (int r = 0; r < rounds; r++)
    {
        if (head == nullptr || count <= 0)
        {
            break;
        }

        cout << "=== Round " << (r + 1) << " ===" << endl;

        int currentTime = 0;
        Ad* current = head;
        for (int i = 0; i < count; i++)
        {
            cout << "[" << currentTime << " s] " << current -> title << " (" << current -> duration << " s)" << endl;
            currentTime += current->duration;
            current = current->next;
        }
        cout << "Round " << (r + 1) << " total duration: " << currentTime << " s" << endl;

        current = head;
        for (int i = 0; i < count; i++)
        {
            current -> remainingCycles--;
            current = current -> next;
        }
        removeExpired();
    }
}
// Computes the sum of durations for a single full cycle across all active ads
int AdBroadcaster :: totalCyclesDuration()const
{
    if (head == nullptr || count <= 0)
    {
        return 0;
    }
    int total = 0;
    Ad* current = head;
    do
    {
        total += current -> duration;
        current = current -> next;
    } while (current != head);
    return total;
}
// Prints each active advertisement along with its duration and remaining cycles
void AdBroadcaster :: printActiveAds()const
{
    if (head == nullptr || count <= 0)
    {
        cout<<"No Ads in this list.\n"<<endl;
        return;
    }
    cout << "The Ads:" << endl;
    Ad* temp = head;
    do
    {
        cout << temp -> title << " | " << temp -> duration << "s | "<< temp -> remainingCycles << "cycles left "<<endl;
        temp = temp -> next;
    } while (temp != head);
}