#pragma once
#include <string>
#include <vector>
#include "Contact_GX.h"

using namespace std;

// One node = one name. Contacts sharing the same name (ignoring case) share the node.
class BSTNode_GX {
public:
    string name;
    vector<Contact_GX*> contacts;   // pointers only; the list owns the contacts
    BSTNode_GX* right;
    BSTNode_GX* left;

    BSTNode_GX(Contact_GX* item) {
        name = item->Name;
        contacts.push_back(item);
        right = left = nullptr;
    }
};

// h = tree height, k = number of contacts sharing one name.
// h is O(log n) on average and O(n) in the worst case (names inserted in sorted order).
class BST_GX {
private:
    BSTNode_GX* root;

    // Returns the root of this subtree after insertion
    static BSTNode_GX* insertNode(BSTNode_GX* pnode, Contact_GX* cont) {
        if (pnode == nullptr) {
            return new BSTNode_GX(cont);
        }
        switch (Contact_GX::compareNames(cont->Name, pnode->name)) {
            case -1:
                pnode->left = insertNode(pnode->left, cont);
                break;
            case 0:
                pnode->contacts.push_back(cont);
                break;
            default:
                pnode->right = insertNode(pnode->right, cont);
                break;
        }
        return pnode;
    }

    // Returns the node with this name, or nullptr if not found
    static BSTNode_GX* findNode(BSTNode_GX* pnode, const string& contact_name) {
        if (pnode == nullptr) {
            return nullptr;
        }
        switch (Contact_GX::compareNames(contact_name, pnode->name)) {
            case -1:
                return findNode(pnode->left, contact_name);
            case 0:
                return pnode;
            default:
                return findNode(pnode->right, contact_name);
        }
    }

    // Returns the leftmost (smallest) node of a subtree
    static BSTNode_GX* FindMin(BSTNode_GX* pnode) {
        if (pnode == nullptr)
            return nullptr;
        else if (pnode->left == nullptr)
            return pnode;
        else
            return FindMin(pnode->left);
    }

    // Returns the root of this subtree after removing this exact contact.
    // removed becomes true if the contact was found.
    static BSTNode_GX* Remove(BSTNode_GX* pnode, const Contact_GX* contact, bool& removed) {
        if (pnode == nullptr)
            return nullptr;

        switch (Contact_GX::compareNames(contact->Name, pnode->name)) {
            case -1:
                pnode->left = Remove(pnode->left, contact, removed);
                return pnode;

            case 1:
                pnode->right = Remove(pnode->right, contact, removed);
                return pnode;

            default: {   // same name
                // Find this exact contact (compare addresses)
                auto it = pnode->contacts.begin();
                while (it != pnode->contacts.end() && *it != contact)
                    ++it;
                if (it == pnode->contacts.end())
                    return pnode;                 // not in this node

                pnode->contacts.erase(it);        // removes the pointer, not the contact
                removed = true;

                if (!pnode->contacts.empty())
                    return pnode;                 // others share the name: keep the node

                // case 1: no children
                if (pnode->left == nullptr && pnode->right == nullptr) {
                    delete pnode;
                    return nullptr;
                }
                // case 2: one child
                else if (pnode->left == nullptr) {
                    BSTNode_GX* child = pnode->right;
                    delete pnode;
                    return child;
                }
                else if (pnode->right == nullptr) {
                    BSTNode_GX* child = pnode->left;
                    delete pnode;
                    return child;
                }
                // case 3: two children
                else {
                    const BSTNode_GX* successor = FindMin(pnode->right);
                    pnode->name = successor->name;
                    pnode->contacts = successor->contacts;

                    // Remove the old successor node by removing each of its contacts.
                    // Iterate over a copy, because Remove changes the successor's vector.
                    const vector<Contact_GX*> moved = successor->contacts;
                    bool ignored = false;
                    for (const Contact_GX* c : moved)
                        pnode->right = Remove(pnode->right, c, ignored);
                    return pnode;
                }
            }
        }
    }

    // Frees every node of this subtree (postorder). Contacts are not deleted.
    static void destroyNode(const BSTNode_GX* pnode) {
        if (pnode == nullptr) return;
        destroyNode(pnode->left);
        destroyNode(pnode->right);
        delete pnode;
    }

public:
    BST_GX() {
        root = nullptr;
    }

    // Frees all nodes (the contacts belong to the list). Time Complexity: O(n)
    ~BST_GX() {
        destroyNode(root);
        root = nullptr;
    }

    // Copying is disabled so two trees never share the same nodes
    BST_GX(const BST_GX&) = delete;
    BST_GX& operator=(const BST_GX&) = delete;

    // A null contact is ignored. Time Complexity: O(h)
    void Insert(Contact_GX* cont) {
        if (cont == nullptr) return;
        root = insertNode(root, cont);
    }

    // Returns all contacts with this name (empty if there are none).
    // Time Complexity: O(h + k)
    vector<Contact_GX*> Search(const string& contact_name) const {
        if (const auto result = findNode(root, contact_name); result == nullptr)
            return {};
        else
            return result->contacts;
    }

    // Removes this exact contact; call it before renaming or deleting the contact.
    // Returns true if it was removed. Time Complexity: O(h + k)
    bool Remove(const Contact_GX* contact) {
        if (contact == nullptr) return false;
        bool removed = false;
        root = Remove(root, contact, removed);
        return removed;
    }
};
