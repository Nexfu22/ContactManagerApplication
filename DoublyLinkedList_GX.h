#pragma once
#include <iostream>
#include <string>
#include "Contact_GX.h"

using namespace std;


class DoublyLinkedList_GX
{
private:
    Contact_GX* head;
    Contact_GX* tail;
    int size;

public:
    DoublyLinkedList_GX()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }



    bool insertSorted(Contact_GX* contact)
    {
        if (contact == nullptr)
            return false;


        if (contact->_ownerList != nullptr || contact->prev != nullptr || contact->next != nullptr)
            return false;


        if (head == nullptr)
        {
            head = contact;
            tail = contact;
        }


        else if (Contact_GX::compareNames(contact->Name, head->Name) < 0) //new contact is first in alphabetical order before head
        {
            contact->next = head;
            head->prev = contact;
            head = contact;
        }


        else if (Contact_GX::compareNames(contact->Name, tail->Name) >= 0) //tail is first in alphabetical order before new contact
        {
            contact->prev = tail;
            tail->next = contact;
            tail = contact;
        }



        else
        {
            Contact_GX* current = head->next;

            while (current != nullptr && Contact_GX::compareNames(current->Name, contact->Name) <= 0)//contact is second in alphabetical order after current contact
            {
                current = current->next;
            }

            //if new contact become first in alpha order before the current contact while loop will stop
            Contact_GX* previous = current->prev;

            contact->prev = previous;
            contact->next = current;

            previous->next = contact;
            current->prev = contact;
        }

        contact->_ownerList = this;
        size++;
        return true;
    }



    bool unlink(Contact_GX* contact)
    {
        if (contact == nullptr || contact->_ownerList != this)
            return false;


        if (contact->prev != nullptr) //contact isn't head
            contact->prev->next = contact->next;
        else //the contact is head
            head = contact->next;


        if (contact->next != nullptr) //contact isn't tail
            contact->next->prev = contact->prev;
        else // contact is tail
            tail = contact->prev;

        // the contact in memory became free, not interrupted with any list
        contact->prev = nullptr;
        contact->next = nullptr;
        contact->_ownerList = nullptr;

        size--;
        return true;
    }



    // Prints the contacts in A-Z order. Time Complexity: O(N)
    void displayAll()
    {
        if (head == nullptr)  // empty list
        {
            cout << "No contacts found.\n";
            return;
        }

        cout << "\n=== All Contacts (A-Z) ===\n";

        for (Contact_GX* current = head; current != nullptr; current = current->next)
        {
            cout << current->Name << " | "
                 << current->Phone << " | "
                 << current->Email << '\n';
        }

        cout << "==========================\n";
    }

    int getSize()
    {
        return size;
    }

    bool isEmpty()
    {
        return head == nullptr;
    }

    Contact_GX* getHead()
    {
        return head;
    }

    Contact_GX* getTail()
    {
        return tail;
    }



    ~DoublyLinkedList_GX()
    {
        Contact_GX* current = head;

        while (current != nullptr)
        {
            Contact_GX* nextContact = current->next;

            current->prev = nullptr;
            current->next = nullptr;
            current->_ownerList = nullptr;

            delete current;
            current = nextContact;
        }

        head = nullptr;
        tail = nullptr;
        size = 0;
    }
};


