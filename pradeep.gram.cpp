#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

// ---------------- PERSON CLASS ----------------
class Person {
public:
    string name;
    int age;

    void input() {
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
    }

    void display() {
        cout << "Name: " << name << ", Age: " << age << endl;
    }
};

// ---------------- FAMILY CLASS ----------------
class Family {
public:
    int id;
    string familyName;
    vector<Person> members;

    void input(int fid) {
        id = fid;
        cout << "Enter Family Name: ";
        cin.ignore();
        getline(cin, familyName);

        int n;
        cout << "Enter number of members: ";
        cin >> n;

        for(int i = 0; i < n; i++) {
            Person p;
            p.input();
            members.push_back(p);
        }
    }

    void display() {
        cout << "Family ID: " << id << ", Name: " << familyName << endl;
        for(auto &m : members)
            m.display();
    }
};

// ---------------- HOUSE CLASS ----------------
class House {
public:
    int houseNo;
    Family family;

    void input(int fid) {
        cout << "Enter House Number: ";
        cin >> houseNo;
        family.input(fid);
    }

    void display() {
        cout << "House No: " << houseNo << endl;
        family.display();
    }
};

// ---------------- PROJECT CLASS ----------------
class Project {
public:
    int pid;
    string name;
    string status;

    void input(int id) {
        pid = id;
        cout << "Enter Project Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Status (planned/ongoing/completed): ";
        cin >> status;
    }

    void display() {
        cout << "ID: " << pid << ", Project: " << name << ", Status: " << status << endl;
    }
};

// ---------------- INCIDENT CLASS ----------------
class Incident {
public:
    int id;
    string issue;

    void input(int i) {
        id = i;
        cout << "Enter Incident Description: ";
        cin.ignore();
        getline(cin, issue);
    }

    void display() {
        cout << "Incident ID: " << id << ", Issue: " << issue << endl;
    }
};

// ---------------- USER CLASS ----------------
class User {
public:
    virtual void view() = 0;
};

// ---------------- PUBLIC USER ----------------
class PublicUser : public User {
public:
    void view() {
        cout << "Public User: Limited Access View\n";
    }
};

// ---------------- SARPANCH USER ----------------
class Sarpanch : public User {
public:
    void view() {
        cout << "Sarpanch: Full Access View\n";
    }
};

// ---------------- MAIN FUNCTION ----------------
int main() {
    vector<House> houses;
    vector<Project> projects;
    vector<Incident> incidents;

    int choice, fid = 1, pid = 1, iid = 1;

    do {
        cout << "\n--- Village System Menu ---\n";
        cout << "1. Add House & Family\n";
        cout << "2. Add Project\n";
        cout << "3. Report Incident\n";
        cout << "4. View Houses\n";
        cout << "5. Login User\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {

        case 1: {
            House h;
            h.input(fid++);
            houses.push_back(h);
            break;
        }

        case 2: {
            Project p;
            p.input(pid++);
            projects.push_back(p);
            break;
        }

        case 3: {
            Incident it;
            it.input(iid++);
            incidents.push_back(it);
            break;
        }

        case 4:
            for(auto &h : houses)
                h.display();
            break;

        case 5: {
            int ch;
            cout << "Login as 1.Public  2.Sarpanch: ";
            cin >> ch;

            User *u;
            if(ch == 1) u = new PublicUser();
            else u = new Sarpanch();

            u->view();
            delete u;
            break;
        }

        case 0:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while(choice != 0);

    return 0;
}
