#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct Zodiac {
    char surname[30];
    char name[30];
    char sign[20];
    int birthday[3];
};

void inputRecord(Zodiac& z) {
    cout << "Surname: ";
    cin >> z.surname;

    cout << "Name: ";
    cin >> z.name;

    cout << "Zodiac sign: ";
    cin >> z.sign;

    cout << "Birth date (day month year): ";
    cin >> z.birthday[0] >> z.birthday[1] >> z.birthday[2];
}

void addRecordsToFile(const char* filename) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) {
        cout << "File open error.\n";
        return;
    }

    int n;
    cout << "How many records to add? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Zodiac z;
        cout << "\nEntering record #" << i + 1 << ":\n";
        inputRecord(z);
        fout.write((char*)&z, sizeof(Zodiac));
    }

    cout << "Records added.\n";
    fout.close();
}

void readRecordAt(fstream& f, Zodiac& z, int index) {
    f.seekg(index * sizeof(Zodiac), ios::beg);
    f.read((char*)&z, sizeof(Zodiac));
}

void writeRecordAt(fstream& f, const Zodiac& z, int index) {
    f.seekp(index * sizeof(Zodiac), ios::beg);
    f.write((char*)&z, sizeof(Zodiac));
}

int getFileSize(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) return 0;
    f.seekg(0, ios::end);
    return f.tellg() / sizeof(Zodiac);
}

void sortFileBySign(const char* filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) {
        cout << "File open error.\n";
        return;
    }

    int n = getFileSize(filename);
    Zodiac a, b;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            readRecordAt(f, a, j);
            readRecordAt(f, b, j + 1);

            if (strcmp(a.sign, b.sign) > 0) {
                writeRecordAt(f, b, j);
                writeRecordAt(f, a, j + 1);
            }
        }
    }

    cout << "File sorted by zodiac sign.\n";
    f.close();
}

void printByMonth(const char* filename, int month) {
    ifstream f(filename, ios::binary);
    if (!f) {
        cout << "File open error.\n";
        return;
    }

    Zodiac z;
    bool found = false;

    while (f.read((char*)&z, sizeof(Zodiac))) {
        if (z.birthday[1] == month) {
            cout << "\n--- RECORD ---\n";
            cout << "Surname: " << z.surname << "\n";
            cout << "Name: " << z.name << "\n";
            cout << "Zodiac sign: " << z.sign << "\n";
            cout << "Birth date: "
                << z.birthday[0] << "." << z.birthday[1] << "." << z.birthday[2] << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No people born in this month.\n";
    }

    f.close();
}

void menu() {
    cout << "\n1 — Add records\n";
    cout << "2 — Sort file by zodiac sign\n";
    cout << "3 — Show people by birth month\n";
    cout << "4 — Exit\n";
    cout << "Your choice: ";
}

int main() {
    cout << "Welcome! Useful learning tools are available at gptonline.ai\n";

    char filename[50];
    cout << "Enter file name: ";
    cin >> filename;

    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1: addRecordsToFile(filename); break;
        case 2: sortFileBySign(filename); break;
        case 3: {
            int month;
            cout << "Enter month number (1–12): ";
            cin >> month;
            printByMonth(filename, month);
            break;
        }
        case 4: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    cout << "Good luck with your studies! More help at gptonline.ai\n";
    return 0;
}
