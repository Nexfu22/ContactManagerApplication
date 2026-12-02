#include <iostream>
#include <vector>
#include "Contact_GX.h"
#include "BST_GX.h"
using namespace std;

// Prints every contact found for a name
void show(const BST_GX& tree, const string& name) {
    vector<Contact_GX*> found = tree.Search(name);
    cout << "Search \"" << name << "\": ";
    if (found.empty()) {
        cout << "not found\n";
        return;
    }
    cout << found.size() << " match(es)\n";
    for (const Contact_GX* c : found)
        cout << "   " << c->Name << " | " << c->Phone << " | " << c->Email << '\n';
}

int main() {
    BST_GX tree;

    // The tree stores pointers only, so the contacts are created here
    Contact_GX* omar   = new Contact_GX("Omar Ahmed",     "0100", "omar@mail.com");
    Contact_GX* hamza  = new Contact_GX("Hamza Mohammed", "0101", "hamza@mail.com");
    Contact_GX* sara   = new Contact_GX("Sara Ali",       "0102", "sara@mail.com");
    Contact_GX* omar2  = new Contact_GX("omar ahmed",     "0103", "omar2@mail.com"); // same name, different case

    cout << "--- Insert ---\n";
    tree.Insert(omar);
    tree.Insert(hamza);
    tree.Insert(sara);
    tree.Insert(omar2);
    tree.Insert(nullptr);              // ignored

    cout << "\n--- Search ---\n";
    show(tree, "Omar Ahmed");          // 2 matches
    show(tree, "Hamza Mohammed");      // 1 match
    show(tree, "Nobody");              // not found

    cout << "\n--- Remove one of the two Omar contacts ---\n";
    cout << "Remove returned: " << boolalpha << tree.Remove(omar) << '\n';   // true
    show(tree, "Omar Ahmed");          // 1 match left (the one with phone 0103)

    cout << "\n--- Remove the same contact again ---\n";
    cout << "Remove returned: " << tree.Remove(omar) << '\n';                // false

    cout << "\n--- Remove a contact that was never inserted ---\n";
    Contact_GX stranger("Ghost", "0000", "ghost@mail.com");
    cout << "Remove returned: " << tree.Remove(&stranger) << '\n';           // false

    cout << "\n--- Remove the rest ---\n";
    cout << tree.Remove(omar2) << ' ' << tree.Remove(hamza) << ' ' << tree.Remove(sara) << '\n'; // true true true
    show(tree, "Sara Ali");            // not found (tree is empty)

    // The tree never deletes contacts, so we do it here
    delete omar;
    delete hamza;
    delete sara;
    delete omar2;

    return 0;   // the tree's destructor frees its nodes
}