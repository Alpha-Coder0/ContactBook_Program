#include <iostream>
#include <string>
#include <limits>
using namespace std;

//-----------------------Main Contact---------------------------;
class Contact {
private:
    string name;
    string email;
    string phone_number;
    string city;

public:
    Contact(string n, string e, string p_n, string c)
        : name(n), email(e), phone_number(p_n), city(c) {
    }

    string getName() { return name; }
    string getEmail() { return email; }
    string getPhone_number() { return phone_number; }
    string getCity() { return city; }

    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPhone(string p) { phone_number = p; }
    void setCity(string c) { city = c; }
};

// --------------------BUSINESS CONTACT ------------------------;
class Private_Contact : public Contact {
private:
    string company;
    string fax;

public:
    Private_Contact(string n, string e, string p_n, string c,
        string co, string f)
        : Contact(n, e, p_n, c), company(co), fax(f) {
    }

    string getCompany() { return company; }
    string getFax() { return fax; }
};

// ------------------- PERSONAL CONTACT ------------------------;
class personal_contact : public Contact {
private:
    string birthday;

public:
    personal_contact(string n, string e, string p_n, string c,
        string birth)
        : Contact(n, e, p_n, c), birthday(birth) {
    }

    string getBirthday() { return birthday; }
};

//------------------Functions of the App------------------------;

void addContact(Contact* contact[], int& count) {
    if (count >= 100) {
        cout << "The Address Book is full\n";
        return;
    }

    string choice;
    cout << "Add personal or business or normal (P/B/N): ";
    cin >> choice;

    string n, e, p_n, c;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter name: ";
    getline(cin, n);

    cout << "Enter phone: ";
    cin >> p_n;

    cout << "Enter email: ";
    cin >> e;

    cout << "Enter city: ";
    cin >> c;

    if (choice == "P" || choice == "p") {
        string b;
        cout << "Enter birthday: ";
        cin >> b;

        contact[count] = new personal_contact(n, e, p_n, c, b);
    }
    else if (choice == "B" || choice == "b") {
        string comp, fax;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter company: ";
        getline(cin, comp);

        cout << "Enter fax: ";
        cin >> fax;

        contact[count] = new Private_Contact(n, e, p_n, c, comp, fax);
    }
    else if (choice == "N" || choice == "n") {
        contact[count] = new Contact(n, e, p_n, c);
    }
    else {
        cout << "Invalid choice. Saving as normal contact...\n";
        contact[count] = new Contact(n, e, p_n, c);
    }

    count++;
    cout << "Contact added!\n";
}

int searchContact(Contact* contact[], int& count) {
    string query;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter name or phone to search: ";
    getline(cin, query);
    for (int i = 0; i < count; i++) {
        if (query == contact[i]->getName() ||query == contact[i]->getPhone_number()) {

            cout << "Contact Found Successfully..\n";
            cout << "Name: " << contact[i]->getName() << endl;
            cout << "Phone: " << contact[i]->getPhone_number() << endl;
            cout << "Email: " << contact[i]->getEmail() << endl;
            cout << "City: " << contact[i]->getCity() << endl;

            return i;
        }
    }

    cout << "Contact not found.\n";
    return -1;
}

int editContact(Contact* contact[], int& count) {
    int index = searchContact(contact, count);
    if (index == -1) {
        return -1;
    }
    string newName, newNum, newEmail, newCity;
    cout << "Enter new name: ";
    getline(cin, newName);

    cout << "Enter new phone: ";
    cin >> newNum;

    cout << "Enter new email: ";
    cin >> newEmail;

    cout << "Enter new city: ";
    cin >> newCity;

    contact[index]->setName(newName);
    contact[index]->setPhone(newNum);
    contact[index]->setEmail(newEmail);
    contact[index]->setCity(newCity);

    cout << "Contact updated successfully!\n";

    return index;
}

//---------------------------Main-------------------------------;

int main() {
    Contact* contacts[100];
    int count = 0;
    int choice;
    cout << "----Welcome To Digital Addresses book Project, ( ^_____^ ) ----\n";
    cout << "\n----Let's Start Working..... (^_~) ----\n";

    do {
        cout << "\n===== DIGITAL ADDRESS BOOK =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Edit Contact\n";
        cout << "4. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
        case 1: addContact(contacts, count); break;
        case 2: searchContact(contacts, count); break;
        case 3: editContact(contacts, count); break;
        case 4: cout << "Exiting...\n"; break;
        default: cout << "Invalid option!\n"; break;
        }

    } while (choice != 4);

    for (int i = 0; i < count; i++)
        delete contacts[i];

    return 0;
}