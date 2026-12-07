#pragma once
#include <iostream>
#include <string>
#include <cctype>

using namespace std;


class DoublyLinkedList_GX;

class Contact_GX
{
private:
    DoublyLinkedList_GX* _ownerList;
    friend class DoublyLinkedList_GX;

public:
    string Name;
    string Phone;
    string Email;

    Contact_GX* prev; //node pointer
    Contact_GX* next;

    Contact_GX(const string &contactName, const string &contactPhone, const string &contactEmail)
    {
        Name = contactName;
        Phone = contactPhone;
        Email = contactEmail;

        prev = nullptr;
        next = nullptr;
        _ownerList = nullptr;
    }


    // Compare two names without considering case letters.
    // Returns -1 if firstName comes first, 0 if equal, 1 if secondName comes first.
    static int compareNames(const string &firstName, const string &secondName)
    {
        string::size_type i = 0;

        while (i < firstName.length() && i < secondName.length())
        {
            char firstChar = tolower((unsigned char)firstName[i]);
            char secondChar = tolower((unsigned char)secondName[i]);

            if (firstChar < secondChar)
                return -1;

            if (firstChar > secondChar)
                return 1;

            i++;
        }

        if (firstName.length() < secondName.length())
            return -1;

        if (firstName.length() > secondName.length())
            return 1;

        return 0;
    }
};
