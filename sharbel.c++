#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <random>

using namespace std;

const int AMOUNT = 1000000;
const int MAX_EXTRA_LENGTH = 12;
const string FILE_NAME = "sharbel_passwords.txt";

int randomNumber(int min, int max, mt19937 &gen) {
    uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

char randomChar(const string &chars, mt19937 &gen) {
    uniform_int_distribution<> dist(0, chars.size() - 1);
    return chars[dist(gen)];
}

string generatePassword(mt19937 &gen) {
    string base = "Sharbel";

    string chars =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%_ ";

    int extraLength = randomNumber(1, MAX_EXTRA_LENGTH, gen);

    string password = base;

    for (int i = 0; i < extraLength; i++) {
        password += randomChar(chars, gen);
    }

    return password;
}

int main() {
    random_device rd;
    mt19937 gen(rd());

    set<string> existingPasswords;

    // 1. Läs in gamla lösenord från filen
    ifstream readFile(FILE_NAME);

    string password;

    while (getline(readFile, password)) {
        if (!password.empty()) {
            existingPasswords.insert(password);
        }
    }

    readFile.close();

    // 2. Skapa 10 nya lösenord som inte redan finns
    set<string> newPasswords;

    while (newPasswords.size() < AMOUNT) {
        string newPassword = generatePassword(gen);

        if (existingPasswords.find(newPassword) == existingPasswords.end()) {
            existingPasswords.insert(newPassword);
            newPasswords.insert(newPassword);
        }
    }

    // 3. Lägg till nya lösenord längst ner i filen
    ofstream writeFile(FILE_NAME, ios::app);

    if (!writeFile) {
        cout << "Kunde inte öppna filen." << endl;
        return 1;
    }

    for (const string &newPassword : newPasswords) {
        writeFile << newPassword << endl;
    }

    writeFile.close();

    cout << AMOUNT << " nya unika lösenord har lagts till i "
         << FILE_NAME << endl;

    cout << "Totalt antal lösenord nu: "
         << existingPasswords.size() << endl;

    return 0;
}
