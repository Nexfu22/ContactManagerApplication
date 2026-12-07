#pragma once
#include <string>
#include <unordered_map>
#include "Contact_GX.h"

using namespace std;
class HashTable_GX
{
private:
    unordered_map<string, Contact_GX*> table;
public:
    bool Insert(const string &phone, Contact_GX* contact)
    {
        if (contact == nullptr)
            return false;

        return table.emplace(phone, contact).second;
    }
    Contact_GX* Search(const string &phone) const
    {
        const auto it = table.find(phone);

        if (it == table.end())
            return nullptr;

        return it->second;
    }

    bool Contains(const string &phone) const
    {
        return table.find(phone) != table.end();
    }
    bool Remove(const string &phone)
    {
        return table.erase(phone) > 0;
    }

    int getSize() const
    {
        return static_cast<int>(table.size());
    }

    bool isEmpty() const
    {
        return table.empty();
    }
};
