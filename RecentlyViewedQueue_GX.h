#pragma once
#include <iostream>
#include <unordered_map>
#include "Contact_GX.h"

using namespace std;

class RecentNode_GX
{
public:
    Contact_GX* contact;
    RecentNode_GX* prev;
    RecentNode_GX* next;

    RecentNode_GX(Contact_GX* c)
        : contact(c), prev(nullptr), next(nullptr) {}
};

// Doubly Linked List tracking up to 5 most recently accessed contacts in O(1) time.
class RecentlyViewedQueue_GX
{
private:
    static const int MAX_CAPACITY = 5;
    RecentNode_GX* head;
    RecentNode_GX* tail;
    int size;
    unordered_map<const Contact_GX*, RecentNode_GX*> nodeMap;

    void unlinkNode(RecentNode_GX* node)
    {
        if (node->prev != nullptr)
            node->prev->next = node->next;
        else
            head = node->next;

        if (node->next != nullptr)
            node->next->prev = node->prev;
        else
            tail = node->prev;

        node->prev = nullptr;
        node->next = nullptr;
    }

    void pushFront(RecentNode_GX* node)
    {
        node->prev = nullptr;
        node->next = head;

        if (head != nullptr)
            head->prev = node;
        else
            tail = node;

        head = node;
    }

public:
    RecentlyViewedQueue_GX() : head(nullptr), tail(nullptr), size(0) {}

    RecentlyViewedQueue_GX(const RecentlyViewedQueue_GX&) = delete;
    RecentlyViewedQueue_GX& operator=(const RecentlyViewedQueue_GX&) = delete;

    ~RecentlyViewedQueue_GX()
    {
        RecentNode_GX* current = head;
        while (current != nullptr)
        {
            RecentNode_GX* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
        nodeMap.clear();
    }

    // Time Complexity: O(1)
    void recordAccess(Contact_GX* contact)
    {
        if (contact == nullptr)
            return;

        auto it = nodeMap.find(contact);
        if (it != nodeMap.end())
        {
            RecentNode_GX* existing = it->second;
            if (existing != head)
            {
                unlinkNode(existing);
                pushFront(existing);
            }
            return;
        }

        RecentNode_GX* newNode = new RecentNode_GX(contact);
        pushFront(newNode);
        nodeMap.emplace(contact, newNode);
        size++;

        if (size > MAX_CAPACITY)
        {
            RecentNode_GX* oldest = tail;
            unlinkNode(oldest);
            nodeMap.erase(oldest->contact);
            delete oldest;
            size--;
        }
    }

    // Time Complexity: O(1) - removes contact if deleted from the system
    void removeContact(const Contact_GX* contact)
    {
        if (contact == nullptr)
            return;

        auto it = nodeMap.find(contact);
        if (it == nodeMap.end())
            return;

        RecentNode_GX* node = it->second;
        unlinkNode(node);
        nodeMap.erase(it);
        delete node;
        size--;
    }

    void display() const
    {
        if (head == nullptr)
        {
            cout << "No recently viewed contacts.\n";
            return;
        }

        cout << "\n=== Recently Viewed Contacts (Most Recent First) ===\n";
        int index = 1;
        for (RecentNode_GX* current = head; current != nullptr; current = current->next)
        {
            cout << index++ << ". " << current->contact->Name
                 << " | " << current->contact->Phone
                 << " | " << current->contact->Email << '\n';
        }
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
};
