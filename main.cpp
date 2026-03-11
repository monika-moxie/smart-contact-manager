#include <iostream>
#include <unordered_map>
#include <vector>
#include "contact.h"
#include "trie.h"

using namespace std;

unordered_map<string, Contact> contacts;
Trie trie;

void addContact() {
    Contact c;

    cout << "Enter Name: ";
    cin >> c.name;

    cout << "Enter Phone: ";
    cin >> c.phone;

    cout << "Enter Email: ";
    cin >> c.email;

    contacts[c.name] = c;
    trie.insert(c.name);

    cout << "Contact Added Successfully\n";
}

void searchContact() {
    string name;
    cout << "Enter Name to Search: ";
    cin >> name;

    if(contacts.find(name) != contacts.end()) {
        Contact c = contacts[name];
        cout << "Name: " << c.name << endl;
        cout << "Phone: " << c.phone << endl;
        cout << "Email: " << c.email << endl;
    } else {
        cout << "Contact Not Found\n";
    }
}

void suggestContacts() {
    string prefix;
    cout << "Enter Name Prefix: ";
    cin >> prefix;

    vector<string> suggestions = trie.getSuggestions(prefix);

    if(suggestions.empty()) {
        cout << "No suggestions found\n";
        return;
    }

    cout << "Suggestions:\n";
    for(string name : suggestions)
        cout << name << endl;
}

void deleteContact() {
    string name;
    cout << "Enter Name to Delete: ";
    cin >> name;

    if(contacts.erase(name))
        cout << "Contact Deleted\n";
    else
        cout << "Contact Not Found\n";
}

void displayContacts() {
    for(auto &entry : contacts) {
        Contact c = entry.second;
        cout << c.name << " | " << c.phone << " | " << c.email << endl;
    }
}

int main() {

    int choice;

    while(true) {

        cout << "\n===== Smart Contact Manager =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Suggest Contacts\n";
        cout << "4. Delete Contact\n";
        cout << "5. Display Contacts\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {

            case 1: addContact(); break;
            case 2: searchContact(); break;
            case 3: suggestContacts(); break;
            case 4: deleteContact(); break;
            case 5: displayContacts(); break;
            case 6: exit(0);

            default: cout << "Invalid choice\n";
        }
    }
}