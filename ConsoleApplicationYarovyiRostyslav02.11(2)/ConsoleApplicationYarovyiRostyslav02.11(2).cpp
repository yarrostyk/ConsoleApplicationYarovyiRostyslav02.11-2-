#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Directory {
private:
    string companyName;
    string owner;
    string numPhone;   // змінили int на string
    string address;
    string typeOfActivity;
public:
    Directory() : companyName(""), owner(""), numPhone(""), address(""), typeOfActivity("") {}

    Directory(string cName, string own, string nPhone, string addr, string typeAct)
        : companyName(cName), owner(own), numPhone(nPhone), address(addr), typeOfActivity(typeAct) {
    }

    void show() const {
        cout << "Company Name: " << companyName << endl;
        cout << "Owner: " << owner << endl;
        cout << "Phone Number: " << numPhone << endl;
        cout << "Address: " << address << endl;
        cout << "Type of Activity: " << typeOfActivity << endl;
        cout << "------------------------" << endl;
    }

    friend ostream& operator<<(ostream& os, const Directory& dir) {
        os << dir.companyName << ","
            << dir.owner << ","
            << dir.numPhone << ","
            << dir.address << ","
            << dir.typeOfActivity;
        return os;
    }

    friend istream& operator>>(istream& is, Directory& dir) {
        string temp;
        getline(is, temp, ','); dir.companyName = temp;
        getline(is, temp, ','); dir.owner = temp;
        getline(is, temp, ','); dir.numPhone = temp;
        getline(is, temp, ','); dir.address = temp;
        getline(is, temp);       dir.typeOfActivity = temp;
        return is;
    }

    void SaveToFile(const string& filename) const {
        ofstream test(filename, ios::app);
        if (!test) { cerr << "Error writing file\n"; return; }
        test << *this << endl;
        cout << "Data saved successfully\n";
    }

    static vector<Directory> LoadFromFile(const string& filename) {
        vector<Directory> directories;
        ifstream test(filename);
        if (!test) { cerr << "Error reading file\n"; return directories; }
        Directory dir;
        while (test >> dir) directories.push_back(dir);
        return directories;
    }

    static void searchByName(const vector<Directory>& directories, const string& name) {
        for (const auto& dir : directories)
            if (dir.companyName == name) dir.show();
    }

    static void searchByOwner(const vector<Directory>& directories, const string& owner) {
        for (const auto& dir : directories)
            if (dir.owner == owner) dir.show();
    }

    static void searchByPhoneNumber(const vector<Directory>& directories, const string& phoneNumber) {
        for (const auto& dir : directories)
            if (dir.numPhone == phoneNumber) dir.show();
    }

    static void searchByTypeOfActivity(const vector<Directory>& directories, const string& typeAct) {
        for (const auto& dir : directories)
            if (dir.typeOfActivity == typeAct) dir.show();
    }
};

int main() {
    string filename = "directory.txt";

    ofstream test(filename, ios::app);
    test.close();

    vector<Directory> directories = Directory::LoadFromFile(filename);

    cout << "\nChoose an option:\n";
    cout << "0 - Add new company\n";
    cout << "1 - Search by company name\n";
    cout << "2 - Search by owner name\n";
    cout << "3 - Search by phone number\n";
    cout << "4 - Search by type of activity\n";
    cout << "5 - Exit\n";

    string choiceStr;
    getline(cin, choiceStr);

    if (choiceStr == "0") {
        string name, owner, phone, address, type;
        cout << "Enter company details (Name Owner Phone Address Type) separated by spaces: ";
        cin >> name >> owner >> phone >> address >> type;
        Directory newDir(name, owner, phone, address, type);
        newDir.SaveToFile(filename);
        directories.push_back(newDir);
    }
    else if (choiceStr == "1") {
        string name;
        cout << "Enter company name: ";
        getline(cin, name);
        Directory::searchByName(directories, name);
    }
    else if (choiceStr == "2") {
        string owner;
        cout << "Enter owner name: ";
        getline(cin, owner);
        Directory::searchByOwner(directories, owner);
    }
    else if (choiceStr == "3") {
        string phone;
        cout << "Enter phone number: ";
        getline(cin, phone);
        Directory::searchByPhoneNumber(directories, phone);
    }
    else if (choiceStr == "4") {
        string typeAct;
        cout << "Enter type of activity: ";
        getline(cin, typeAct);
        Directory::searchByTypeOfActivity(directories, typeAct);
    }
    else if (choiceStr == "5") {
        cout << "Exiting program.\n";
    }
    else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
