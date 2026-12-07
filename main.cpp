#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "ContactManager_GX.h"

using namespace std;

const string FILE_NAME = "contacts.txt";
const int EXIT_CHOICE = 11;

string trim(const string& text)
{
    const string::size_type first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    const string::size_type last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Reads one line (spaces allowed). A required field is asked again until it is not empty.
string readLine(const string& prompt, bool required = true)
{
    string value;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
            return "";          // input closed

        value = trim(value);
        if (!required || !value.empty())
            return value;

        cout << "[Error] This field cannot be empty. Try again.\n";
    }
}

// Returns -1 for anything that is not a single whole number.
// If the input is closed (Ctrl+D) the program exits instead of looping forever.
int readMenuChoice()
{
    string line;
    cout << "Choice: ";
    if (!getline(cin, line))
        return EXIT_CHOICE;

    stringstream input(line);
    int choice;
    char extra;
    if (!(input >> choice) || (input >> extra))
        return -1;
    return choice;
}

void printContact(const Contact_GX* contact)
{
    if (!contact) return;
    cout << "Name: " << contact->Name
         << " | Phone: " << contact->Phone
         << " | Email: " << contact->Email << '\n';
}

bool saveToFile(ContactManager_GX& manager)
{
    ofstream out(FILE_NAME);
    if (!out)
    {
        cout << "[Error] Could not open " << FILE_NAME << " for writing.\n";
        return false;
    }

    for (Contact_GX* current = manager.getHead();
         current != nullptr; current = current->next)
    {
        // Tab-separated fields preserve spaces inside names and emails.
        out << current->Name << '\t'
            << current->Phone << '\t'
            << current->Email << '\n';
    }

    if (!out)
    {
        cout << "[Error] A problem occurred while saving.\n";
        return false;
    }

    cout << "[Success] " << manager.getSize()
         << " contact(s) saved to " << FILE_NAME << ".\n";
    return true;
}

void loadFromFile(ContactManager_GX& manager)
{
    ifstream in(FILE_NAME);
    if (!in)
    {
        cout << "[Info] No saved contacts found. Starting empty.\n";
        return;
    }

    string line;
    int loaded = 0, skipped = 0;

    while (getline(in, line))
    {
        if (line.empty()) continue;

        string name, phone, email;
        stringstream row(line);

        if (!getline(row, name, '\t') ||
            !getline(row, phone, '\t') ||
            !getline(row, email) ||
            email.find('\t') != string::npos)
        {
            ++skipped;
            continue;
        }

        // Loading must not be recorded in the undo stack.
        if (manager.addContact(name, phone, email, false) == Status_GX::OK)
            ++loaded;
        else
            ++skipped;
    }

    cout << "[Success] Loaded " << loaded << " contact(s).";
    if (skipped) cout << " Skipped " << skipped << " invalid/duplicate record(s).";
    cout << '\n';
}

void addContact(ContactManager_GX& manager)
{
    string name = readLine("Enter Name: ");
    string phone = readLine("Enter Phone: ");
    string email = readLine("Enter Email: ", false);

    switch (manager.addContact(name, phone, email))
    {
        case Status_GX::OK:
            cout << "[Success] Contact '" << name << "' added.\n";
            break;
        case Status_GX::DUPLICATE_PHONE:
            cout << "[Error] A contact with phone " << phone << " already exists.\n";
            break;
        case Status_GX::INVALID_INPUT:
            cout << "[Error] Name and phone are required and cannot contain tabs or line breaks.\n";
            break;
        default:
            cout << "[Error] Could not add contact.\n";
    }
}

void searchByPhone(ContactManager_GX& manager)
{
    string phone = readLine("Enter Phone: ");
    const Contact_GX* result = manager.searchByPhone(phone);

    if (!result)
    {
        cout << "[Not Found] No contact with phone: " << phone << '\n';
        return;
    }

    cout << "Found -> Name: " << result->Name
         << " | Phone: " << result->Phone
         << " | Email: " << result->Email << '\n';
}

void searchByName(ContactManager_GX& manager)
{
    string name = readLine("Enter Name: ");
    vector<Contact_GX*> matches = manager.searchByName(name);

    if (matches.empty())
    {
        cout << "[Not Found] No contact with name: " << name << '\n';
        return;
    }

    cout << "--- Match for '" << name << "' ---\n";
    for (const Contact_GX* contact : matches)
        printContact(contact);
    cout << "----------------------------------------\n";
}

void searchByPrefix(ContactManager_GX& manager)
{
    string prefix = readLine("Enter Name Prefix: ");
    vector<Contact_GX*> matches = manager.searchByPrefix(prefix);

    if (matches.empty())
    {
        cout << "[Not Found] No contact name starts with: " << prefix << '\n';
        return;
    }

    cout << "--- Matches for '" << prefix << "' ---\n";
    for (const Contact_GX* contact : matches)
        printContact(contact);
    cout << "----------------------------------------\n";
}

void updateContact(ContactManager_GX& manager)
{
    string oldPhone = readLine("Enter Phone to Update: ");
    cout << "Leave a field empty to keep its current value.\n";

    string newName = readLine("Enter New Name: ", false);
    string newPhone = readLine("Enter New Phone: ", false);
    string newEmail = readLine("Enter New Email: ", false);

    switch (manager.updateContact(oldPhone, newName, newPhone, newEmail))
    {
        case Status_GX::OK:
            cout << "[Success] Contact updated.\n";
            break;
        case Status_GX::NOT_FOUND:
            cout << "[Error] Contact not found.\n";
            break;
        case Status_GX::DUPLICATE_PHONE:
            cout << "[Error] The new phone number is already used.\n";
            break;
        case Status_GX::INVALID_INPUT:
            cout << "[Error] Fields cannot contain tabs or line breaks.\n";
            break;
        default:
            cout << "[Error] Could not update contact.\n";
    }
}

void deleteContact(ContactManager_GX& manager)
{
    string phone = readLine("Enter Phone to Delete: ");
    string removedName;

    if (manager.removeByPhone(phone, &removedName))
        cout << "[Deleted] Removed contact '" << removedName << "'.\n";
    else
        cout << "[Error] Contact not found.\n";
}

void undoLastAction(ContactManager_GX& manager)
{
    string description;

    switch (manager.undoLast(description))
    {
        case Status_GX::OK:
            cout << "[Undo] " << description << ".\n";
            break;
        case Status_GX::NOTHING_TO_UNDO:
            cout << "[Info] Nothing to undo.\n";
            break;
        case Status_GX::DUPLICATE_PHONE:
            cout << "[Error] Cannot undo: that phone number is now used by another contact.\n";
            break;
        default:
            cout << "[Error] Cannot undo this action.\n";
    }
}

void showMenu()
{
    cout << "\n1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Search by Name Prefix\n"
         << "5. Update Contact\n"
         << "6. Delete Contact\n"
         << "7. Display All (A-Z)\n"
         << "8. Undo Last Add/Delete\n"
         << "9. Recently Viewed Contacts\n"
         << "10. Save Contacts\n"
         << "11. Exit\n";
}

int main()
{
    ContactManager_GX manager;
    loadFromFile(manager);

    bool running = true;
    while (running)
    {
        showMenu();
        int choice = readMenuChoice();

        switch (choice)
        {
            case 1: addContact(manager); break;
            case 2: searchByPhone(manager); break;
            case 3: searchByName(manager); break;
            case 4: searchByPrefix(manager); break;
            case 5: updateContact(manager); break;
            case 6: deleteContact(manager); break;
            case 7: manager.displayAll(); break;
            case 8: undoLastAction(manager); break;
            case 9: manager.displayRecent(); break;
            case 10: saveToFile(manager); break;
            case EXIT_CHOICE:
                saveToFile(manager);
                cout << "Goodbye!\n";
                running = false;
                break;
            default:
                cout << "[Error] Invalid choice. Enter a number from 1 to " << EXIT_CHOICE << ".\n";
        }
    }
    return 0;
}
