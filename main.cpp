#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "ContactManager_GX.h"

using namespace std;

const string FILE_NAME = "contacts.txt";

string readLine(const string& prompt, bool required = true)
{
    string value;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
            return "";

        if (!required || value.find_first_not_of(" \t\r\n") != string::npos)
            return value;

        cout << "[Error] This field cannot be empty. Try again.\n";
    }
}

int readMenuChoice()
{
    string line;
    cout << "Enter your choice: ";
    getline(cin, line);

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
    cout << "\nName : " << contact->Name
         << "\nPhone: " << contact->Phone
         << "\nEmail: " << contact->Email << '\n';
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

        if (manager.addContact(name, phone, email) == Status_GX::OK)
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
    cout << "\n--- Add Contact ---\n";
    string name = readLine("Enter name: ");
    string phone = readLine("Enter phone: ");
    string email = readLine("Enter email (optional): ", false);

    switch (manager.addContact(name, phone, email))
    {
        case Status_GX::OK:
            cout << "[Success] Contact added.\n";
            break;
        case Status_GX::DUPLICATE_PHONE:
            cout << "[Error] This phone number already exists.\n";
            break;
        case Status_GX::INVALID_INPUT:
            cout << "[Error] Name and phone are required.\n";
            break;
        default:
            cout << "[Error] Could not add contact.\n";
    }
}

void searchByPhone(ContactManager_GX& manager)
{
    cout << "\n--- Search by Phone ---\n";
    string phone = readLine("Enter phone: ");
    Contact_GX* result = manager.searchByPhone(phone);

    if (!result) cout << "[Not Found] No contact with phone: " << phone << '\n';
    else printContact(result);
}

void searchByName(ContactManager_GX& manager)
{
    cout << "\n--- Search by Name ---\n";
    string name = readLine("Enter name: ");
    vector<Contact_GX*> matches = manager.searchByName(name);

    if (matches.empty())
    {
        cout << "[Not Found] No contacts with that name.\n";
        return;
    }

    cout << "[Success] " << matches.size() << " match(es):\n";
    for (const Contact_GX* contact : matches)
        printContact(contact);
}

void updateContact(ContactManager_GX& manager)
{
    cout << "\n--- Update Contact ---\n";
    string oldPhone = readLine("Enter current phone number: ");
    cout << "Leave a field empty to keep its current value.\n";

    string newName = readLine("Enter new name: ", false);
    string newPhone = readLine("Enter new phone: ", false);
    string newEmail = readLine("Enter new email: ", false);

    Status_GX result = manager.updateContact(oldPhone, newName, newPhone, newEmail);
    switch (result)
    {
        case Status_GX::OK:
            cout << "[Success] Contact updated.\n";
            break;
        case Status_GX::NOT_FOUND:
            cout << "[Not Found] No contact with that phone number.\n";
            break;
        case Status_GX::DUPLICATE_PHONE:
            cout << "[Error] The new phone number is already used.\n";
            break;
        case Status_GX::INVALID_INPUT:
            cout << "[Error] Invalid input.\n";
            break;
    }
}

void deleteContact(ContactManager_GX& manager)
{
    cout << "\n--- Delete Contact ---\n";
    string phone = readLine("Enter phone number to delete: ");
    string removedName;

    if (manager.removeByPhone(phone, &removedName))
        cout << "[Success] Deleted contact: " << removedName << '\n';
    else
        cout << "[Not Found] No contact with that phone number.\n";
}

void showMenu()
{
    cout << "\n========== Contact Manager ==========\n"
         << "1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Update Contact\n"
         << "5. Delete Contact\n"
         << "6. Display All (A-Z)\n"
         << "7. Save Contacts\n"
         << "8. Exit\n"
         << "=====================================\n";
}

int main()
{
    ContactManager_GX manager;
    cout << "Welcome to Contact Manager!\n";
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
            case 4: updateContact(manager); break;
            case 5: deleteContact(manager); break;
            case 6:
                cout << "\n--- All Contacts (A-Z) ---\n";
                manager.displayAll();
                break;
            case 7: saveToFile(manager); break;
            case 8:
                saveToFile(manager);
                cout << "Goodbye!\n";
                running = false;
                break;
            default:
                cout << "[Error] Invalid choice. Enter a number from 1 to 8.\n";
        }
    }
    return 0;
}
