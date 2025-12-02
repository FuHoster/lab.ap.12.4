#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// ------------------ STRUCTURE ------------------
struct Note {
    char surname[30];
    char name[30];
    char phone[20];
    int birthday[3]; // day, month, year
};

// ------------------ INPUT CHECKER ------------------
int inputInt(const string& msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) return x;
        cout << "Invalid input! Try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// ------------------ FUNCTIONS ------------------

// Creating and filling file
void createFile(const char* filename) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Error creating file!\n";
        return;
    }

    int n = inputInt("How many records to enter? ");

    for (int i = 0; i < n; i++) {
        Note x;
        cin.ignore();

        cout << "\nEnter surname: ";
        cin.getline(x.surname, 30);

        cout << "Enter name: ";
        cin.getline(x.name, 30);

        cout << "Enter phone: ";
        cin.getline(x.phone, 20);

        x.birthday[0] = inputInt("Day: ");
        x.birthday[1] = inputInt("Month: ");
        x.birthday[2] = inputInt("Year: ");

        fout.write((char*)&x, sizeof(Note));
    }

    fout.close();
    cout << "\nFile created successfully!\n";
}

// Compare function for birthday sorting
bool earlier(const Note& a, const Note& b) {
    if (a.birthday[2] != b.birthday[2])
        return a.birthday[2] < b.birthday[2];
    if (a.birthday[1] != b.birthday[1])
        return a.birthday[1] < b.birthday[1];
    return a.birthday[0] < b.birthday[0];
}

// Sorting records inside a file (bubble sort BUT inside file)
void sortFile(const char* filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) {
        cout << "Error opening file!\n";
        return;
    }

    // Determine number of records
    f.seekg(0, ios::end);
    int size = f.tellg() / sizeof(Note);

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {

            Note a, b;

            f.seekg(j * sizeof(Note));
            f.read((char*)&a, sizeof(Note));

            f.seekg((j + 1) * sizeof(Note));
            f.read((char*)&b, sizeof(Note));

            if (!earlier(a, b)) {
                f.seekp(j * sizeof(Note));
                f.write((char*)&b, sizeof(Note));

                f.seekp((j + 1) * sizeof(Note));
                f.write((char*)&a, sizeof(Note));
            }
        }
    }

    cout << "Sorting completed!\n";
    f.close();
}

// Search by phone number
void searchByPhone(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error opening file!\n";
        return;
    }

    cin.ignore();
    char phone[20];
    cout << "Enter phone to search: ";
    cin.getline(phone, 20);

    Note x;
    bool found = false;

    while (fin.read((char*)&x, sizeof(Note))) {
        if (strcmp(x.phone, phone) == 0) {
            cout << "\nPerson found:\n";
            cout << "Surname: " << x.surname << "\n";
            cout << "Name: " << x.name << "\n";
            cout << "Phone: " << x.phone << "\n";
            cout << "Birthday: " << x.birthday[0] << "."
                << x.birthday[1] << "."
                << x.birthday[2] << "\n";
            found = true;
            break;
        }
    }

    if (!found) cout << "No person with this phone number.\n";

    fin.close();
}

// Display all records
void showFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error opening file!\n";
        return;
    }

    Note x;
    cout << "\n----- FILE CONTENT -----\n";
    while (fin.read((char*)&x, sizeof(Note))) {
        cout << x.surname << " " << x.name
            << ", Phone: " << x.phone
            << ", Birthday: " << x.birthday[0] << "."
            << x.birthday[1] << "."
            << x.birthday[2] << "\n";
    }
    cout << "------------------------\n";

    fin.close();
}

// ------------------ MENU ------------------
void menu(const char* filename) {
    while (true) {
        cout << "\n--- MENU ---\n";
        cout << "1. Create file\n";
        cout << "2. Sort by birthday\n";
        cout << "3. Search by phone\n";
        cout << "4. Show file\n";
        cout << "0. Exit\n";

        int choice = inputInt("Your choice: ");

        switch (choice) {
        case 1: createFile(filename); break;
        case 2: sortFile(filename); break;
        case 3: searchByPhone(filename); break;
        case 4: showFile(filename); break;
        case 0: return;
        default: cout << "Invalid choice!\n";
        }
    }
}

// ------------------ MAIN ------------------
int main() {
    char filename[100];
    cout << "Enter file name: ";
    cin.getline(filename, 100);

    menu(filename);
    return 0;
}
