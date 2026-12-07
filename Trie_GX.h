#pragma once
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>
#include "Contact_GX.h"

using namespace std;

class TrieNode_GX
{
public:
    unordered_map<char, TrieNode_GX*> children;
    vector<Contact_GX*> contacts;
};

class Trie_GX
{
private:
    TrieNode_GX* root;

    static char normalizeChar(char ch)
    {
        return static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }

    static void collectContacts(const TrieNode_GX* node, vector<Contact_GX*>& results)
    {
        if (node == nullptr)
            return;

        for (Contact_GX* c : node->contacts)
            results.push_back(c);

        for (const auto& entry : node->children)
            collectContacts(entry.second, results);
    }

    static bool removeHelper(TrieNode_GX* node, const Contact_GX* contact,
                             const string& name, size_t depth, bool& removed)
    {
        if (node == nullptr)
            return false;

        if (depth == name.length())
        {
            for (auto it = node->contacts.begin(); it != node->contacts.end(); ++it)
            {
                if (*it == contact)
                {
                    node->contacts.erase(it);
                    removed = true;
                    break;
                }
            }
            return node->contacts.empty() && node->children.empty();
        }

        char ch = normalizeChar(name[depth]);
        auto childIt = node->children.find(ch);
        if (childIt == node->children.end())
            return false;

        bool shouldDeleteChild = removeHelper(childIt->second, contact, name, depth + 1, removed);
        if (shouldDeleteChild)
        {
            delete childIt->second;
            node->children.erase(childIt);
        }

        return node->contacts.empty() && node->children.empty();
    }

    static void destroyNode(TrieNode_GX* node)
    {
        if (node == nullptr)
            return;

        for (auto& entry : node->children)
            destroyNode(entry.second);

        delete node;
    }

public:
    Trie_GX()
    {
        root = new TrieNode_GX();
    }

    Trie_GX(const Trie_GX&) = delete;
    Trie_GX& operator=(const Trie_GX&) = delete;

    ~Trie_GX()
    {
        destroyNode(root);
        root = nullptr;
    }

    // Time Complexity: O(L), where L is the length of contact->Name
    void Insert(Contact_GX* contact)
    {
        if (contact == nullptr)
            return;

        TrieNode_GX* current = root;
        for (char rawCh : contact->Name)
        {
            char ch = normalizeChar(rawCh);
            auto it = current->children.find(ch);
            if (it == current->children.end())
            {
                TrieNode_GX* newNode = new TrieNode_GX();
                current->children.emplace(ch, newNode);
                current = newNode;
            }
            else
            {
                current = it->second;
            }
        }
        current->contacts.push_back(contact);
    }

    // Time Complexity: O(L), where L is the length of contact->Name
    bool Remove(const Contact_GX* contact)
    {
        if (contact == nullptr)
            return false;

        bool removed = false;
        removeHelper(root, contact, contact->Name, 0, removed);
        return removed;
    }

    // Time Complexity: O(P + K), where P is prefix length and K is total characters in matched subtree
    vector<Contact_GX*> SearchPrefix(const string& prefix) const
    {
        TrieNode_GX* current = root;
        for (char rawCh : prefix)
        {
            char ch = normalizeChar(rawCh);
            auto it = current->children.find(ch);
            if (it == current->children.end())
                return {};
            current = it->second;
        }

        vector<Contact_GX*> results;
        collectContacts(current, results);
        return results;
    }
};
