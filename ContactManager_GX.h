#pragma once
#include <string>
#include <vector>
#include "Contact_GX.h"
#include "DoublyLinkedList_GX.h"
#include "HashTable_GX.h"
#include "BST_GX.h"

using namespace std;
enum class Status_GX
{
    OK,
    INVALID_INPUT,
    DUPLICATE_PHONE,
    NOT_FOUND
};

class ContactManager_GX
{
private:
    DoublyLinkedList_GX list;
    HashTable_GX   phoneIndex;
    BST_GX  nameIndex;

    static bool isBlank(const string &text)
    {
        return text.find_first_not_of(" \t\r\n") == string::npos;
    }

public:
    ContactManager_GX() = default;
    ContactManager_GX(const ContactManager_GX&) = delete;
    ContactManager_GX& operator=(const ContactManager_GX&) = delete;

    Status_GX addContact(const string &name, const string &phone, const string &email)
    {
        if (isBlank(name) || isBlank(phone))
            return Status_GX::INVALID_INPUT;

        if (phoneIndex.Contains(phone))
            return Status_GX::DUPLICATE_PHONE;

        Contact_GX* contact = new Contact_GX(name, phone, email);

        list.insertSorted(contact);
        phoneIndex.Insert(phone, contact);
        nameIndex.Insert(contact);

        return Status_GX::OK;
    }
    Contact_GX* searchByPhone(const string &phone) const
    {
        return phoneIndex.Search(phone);
    }

    vector<Contact_GX*> searchByName(const string &name) const
    {
        return nameIndex.Search(name);
    }

    Status_GX updateContact(const string &oldPhone, const string &newName,const string &newPhone, const string &newEmail)
    {
        Contact_GX* contact = phoneIndex.Search(oldPhone);

        if (contact == nullptr)
            return Status_GX::NOT_FOUND;

        const bool nameChanged  = !isBlank(newName)  && newName  != contact->Name;
        const bool phoneChanged = !isBlank(newPhone) && newPhone != contact->Phone;

        if (phoneChanged && phoneIndex.Contains(newPhone))
            return Status_GX::DUPLICATE_PHONE;

        if (nameChanged)
        {
            nameIndex.Remove(contact);
            list.unlink(contact);
        }
        if (phoneChanged)
            phoneIndex.Remove(contact->Phone);
        if (nameChanged)
            contact->Name = newName;
        if (phoneChanged)
            contact->Phone = newPhone;
        if (!newEmail.empty())
            contact->Email = newEmail;
        if (phoneChanged)
            phoneIndex.Insert(contact->Phone, contact);
        if (nameChanged)
        {
            list.insertSorted(contact);
            nameIndex.Insert(contact);
        }

        return Status_GX::OK;
    }
    bool removeByPhone(const string &phone, string* removedName = nullptr)
    {
        Contact_GX* contact = phoneIndex.Search(phone);

        if (contact == nullptr)
            return false;

        if (removedName != nullptr)
            *removedName = contact->Name;

        nameIndex.Remove(contact);
        phoneIndex.Remove(phone);
        list.unlink(contact);

        delete contact;
        return true;
    }
    // Used by saveToFile() to traverse contacts without copying them.
    Contact_GX* getHead()
    {
        return list.getHead();
    }

    void displayAll()
    {
        list.displayAll();
    }

    int  getSize()  { return list.getSize(); }
    bool isEmpty()  { return list.isEmpty(); }
    bool isConsistent()
    {
        if (list.getSize() != phoneIndex.getSize())
            return false;

        int count = 0;

        for (Contact_GX* c = list.getHead(); c != nullptr; c = c->next)
        {
            count++;
            if (phoneIndex.Search(c->Phone) != c)
                return false;
            bool inTree = false;
            for (const Contact_GX* match : nameIndex.Search(c->Name))
                if (match == c)
                    inTree = true;
            if (!inTree)
                return false;

            if (c->next != nullptr && Contact_GX::compareNames(c->Name, c->next->Name) > 0)
                return false;
        }

        return count == list.getSize();
    }
};
