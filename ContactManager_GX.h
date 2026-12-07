#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include "Contact_GX.h"
#include "DoublyLinkedList_GX.h"
#include "HashTable_GX.h"
#include "BST_GX.h"
#include "Trie_GX.h"
#include "UndoStack_GX.h"
#include "RecentlyViewedQueue_GX.h"

using namespace std;

enum class Status_GX
{
    OK,
    INVALID_INPUT,
    DUPLICATE_PHONE,
    NOT_FOUND,
    NOTHING_TO_UNDO
};

// Every Contact is allocated once. The list owns it; the hash table, BST,
// Trie and recent list only hold pointers to it.
class ContactManager_GX
{
private:
    DoublyLinkedList_GX    list;        // A-Z display
    HashTable_GX           phoneIndex;  // search by phone
    BST_GX                 nameIndex;   // search by name
    Trie_GX                nameTrie;    // search by name prefix (bonus)
    RecentlyViewedQueue_GX recent;      // last 5 accessed contacts (bonus)
    UndoStack_GX           undo;        // ADD / DELETE history (bonus)

    static bool isBlank(const string &text)
    {
        return text.find_first_not_of(" \t\r\n") == string::npos;
    }

    // Tabs and line breaks would break the save file format.
    static bool hasSeparator(const string &text)
    {
        return text.find_first_of("\t\r\n") != string::npos;
    }

    // Creates the contact and adds it to every structure. No undo record.
    // Time Complexity: O(N) because of the sorted list insertion
    // (the hash table is O(1), the BST O(h), the Trie O(L)).
    Status_GX insertContact(const string &name, const string &phone, const string &email)
    {
        if (isBlank(name) || isBlank(phone) ||
            hasSeparator(name) || hasSeparator(phone) || hasSeparator(email))
            return Status_GX::INVALID_INPUT;

        if (phoneIndex.Contains(phone))
            return Status_GX::DUPLICATE_PHONE;

        Contact_GX* contact = new Contact_GX(name, phone, email);

        list.insertSorted(contact);
        phoneIndex.Insert(phone, contact);
        nameIndex.Insert(contact);
        nameTrie.Insert(contact);

        return Status_GX::OK;
    }

    // Removes the contact from every structure and frees it. No undo record.
    // The contact must be removed from the indexes BEFORE it is deleted.
    void eraseContact(Contact_GX* contact)
    {
        nameIndex.Remove(contact);
        nameTrie.Remove(contact);
        recent.removeContact(contact);
        phoneIndex.Remove(contact->Phone);
        list.unlink(contact);

        delete contact;
    }

public:
    ContactManager_GX() = default;
    ContactManager_GX(const ContactManager_GX&) = delete;
    ContactManager_GX& operator=(const ContactManager_GX&) = delete;

    // recordUndo is false while loading from the file.
    Status_GX addContact(const string &name, const string &phone, const string &email,
                         bool recordUndo = true)
    {
        Status_GX status = insertContact(name, phone, email);

        if (status == Status_GX::OK && recordUndo)
            undo.pushAdd(name, phone, email);

        return status;
    }

    // Time Complexity: O(1) average
    Contact_GX* searchByPhone(const string &phone)
    {
        Contact_GX* contact = phoneIndex.Search(phone);
        recent.recordAccess(contact);
        return contact;
    }

    // Time Complexity: O(h + k)
    vector<Contact_GX*> searchByName(const string &name)
    {
        vector<Contact_GX*> matches = nameIndex.Search(name);

        for (Contact_GX* contact : matches)
            recent.recordAccess(contact);

        return matches;
    }

    // Contacts whose name starts with the prefix, sorted A-Z.
    vector<Contact_GX*> searchByPrefix(const string &prefix) const
    {
        vector<Contact_GX*> matches = nameTrie.SearchPrefix(prefix);

        sort(matches.begin(), matches.end(), [](const Contact_GX* a, const Contact_GX* b)
        {
            const int result = Contact_GX::compareNames(a->Name, b->Name);
            if (result != 0)
                return result < 0;
            return a->Phone < b->Phone;
        });

        return matches;
    }

    // Empty newName / newPhone / newEmail keep the current value.
    Status_GX updateContact(const string &oldPhone, const string &newName,
                            const string &newPhone, const string &newEmail)
    {
        Contact_GX* contact = phoneIndex.Search(oldPhone);

        if (contact == nullptr)
            return Status_GX::NOT_FOUND;

        if (hasSeparator(newName) || hasSeparator(newPhone) || hasSeparator(newEmail))
            return Status_GX::INVALID_INPUT;

        const bool nameChanged  = !isBlank(newName)  && newName  != contact->Name;
        const bool phoneChanged = !isBlank(newPhone) && newPhone != contact->Phone;
        const bool emailChanged = !newEmail.empty()  && newEmail != contact->Email;

        if (phoneChanged && phoneIndex.Contains(newPhone))
            return Status_GX::DUPLICATE_PHONE;

        if (!nameChanged && !phoneChanged && !emailChanged)
            return Status_GX::OK;

        const string previousPhone = contact->Phone;

        // The name decides the position in the list, BST and Trie, so take the
        // contact out of them BEFORE changing the name.
        if (nameChanged)
        {
            nameIndex.Remove(contact);
            nameTrie.Remove(contact);
            list.unlink(contact);
        }
        if (phoneChanged)
            phoneIndex.Remove(contact->Phone);

        if (nameChanged)
            contact->Name = newName;
        if (phoneChanged)
            contact->Phone = newPhone;
        if (emailChanged)
            contact->Email = newEmail;

        if (phoneChanged)
            phoneIndex.Insert(contact->Phone, contact);
        if (nameChanged)
        {
            list.insertSorted(contact);
            nameIndex.Insert(contact);
            nameTrie.Insert(contact);
        }

        undo.updateLatestAdd(previousPhone, contact->Name, contact->Phone, contact->Email);
        return Status_GX::OK;
    }

    // Time Complexity: O(N) in the worst case, because the Trie and BST removals
    // are O(L) and O(h + k); the list unlink and hash removal are O(1).
    bool removeByPhone(const string &phone, string* removedName = nullptr)
    {
        Contact_GX* contact = phoneIndex.Search(phone);

        if (contact == nullptr)
            return false;

        if (removedName != nullptr)
            *removedName = contact->Name;

        undo.pushDelete(contact->Name, contact->Phone, contact->Email);
        eraseContact(contact);
        return true;
    }

    // Reverses the latest ADD or DELETE. description says what was done.
    Status_GX undoLast(string &description)
    {
        if (undo.isEmpty())
            return Status_GX::NOTHING_TO_UNDO;

        const UndoAction_GX action = undo.popAction();

        if (action.type == ActionType_GX::ADD)
        {
            Contact_GX* contact = phoneIndex.Search(action.phone);
            if (contact == nullptr)
                return Status_GX::NOT_FOUND;

            description = "Removed contact '" + contact->Name + "'";
            eraseContact(contact);
            return Status_GX::OK;
        }

        const Status_GX status = insertContact(action.name, action.phone, action.email);
        if (status == Status_GX::OK)
            description = "Restored contact '" + action.name + "'";
        return status;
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

    void displayRecent() const
    {
        recent.display();
    }

    int  getSize()  { return list.getSize(); }
    bool isEmpty()  { return list.isEmpty(); }

    // Checks that the list, hash table and BST agree with each other.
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

            bool inTrie = false;
            for (const Contact_GX* match : nameTrie.SearchPrefix(c->Name))
                if (match == c)
                    inTrie = true;
            if (!inTrie)
                return false;

            if (c->next != nullptr && Contact_GX::compareNames(c->Name, c->next->Name) > 0)
                return false;
        }

        return count == list.getSize();
    }
};
