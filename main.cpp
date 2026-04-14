#include <iostream>
#include <vector>
using namespace std;

//  Base Class 
class Aircraft {
protected:
    string name;
    int speed;
    int distance;
    bool destroyed;

public:
    Aircraft(string n, int s, int d) {
        name = n;
        speed = s;
        distance = d;
        destroyed = false;
    }

    virtual void showType() {
        cout << "Unknown Aircraft\n";
    }

    void showStatus() {
        cout << "\nAircraft Name: " << name;
        cout << "\nSpeed: " << speed << " km/h";
        cout << "\nDistance: " << distance << " km";

        if (destroyed)
            cout << "\nStatus: Destroyed\n";
        else
            cout << "\nStatus: Active\n";
    }

    int getDistance() {
        return distance;
    }

    int getSpeed() {
        return speed;
    }

    string getName() {
        return name;
    }

    void destroy() {
        destroyed = true;
    }

    bool isDestroyed() {
        return destroyed;
    }
};

// Derived Classes
class FighterJet : public Aircraft {
public:
    FighterJet(string n, int s, int d) : Aircraft(n, s, d) {}

    void showType() override {
        cout << "Type: Fighter Jet\n";
    }
};

class Drone : public Aircraft {
public:
    Drone(string n, int s, int d) : Aircraft(n, s, d) {}

    void showType() override {
        cout << "Type: Drone\n";
    }
};

class Bomber : public Aircraft {
public:
    Bomber(string n, int s, int d) : Aircraft(n, s, d) {}

    void showType() override {
        cout << "Type: Bomber\n";
    }
};

//  Radar Class
class Radar {
    int range;

public:
    Radar(int r) {
        range = r;
    }

    bool detect(Aircraft* a) {
        if (a->getDistance() <= range && !a->isDestroyed()) {
            cout << "\nRadar detected " << a->getName() << "!\n";
            return true;
        }
        return false;
    }
};

// Missile Class 
class Missile {
    int maxRange;

public:
    Missile(int r) {
        maxRange = r;
    }

    void launch(Aircraft* a) {
        if (a->getDistance() <= maxRange && !a->isDestroyed()) {
            cout << "\nMissile launched at " << a->getName() << "!\n";
            a->destroy();
            cout << "Target Destroyed!\n";
        } else {
            cout << "\nTarget out of missile range or already destroyed.\n";
        }
    }
};

//  Main Function 
int main() {
    vector<Aircraft*> aircraftList;
    int radarRange;

    cout << "=== AIR DEFENSE SIMULATION SYSTEM ==\n";
    cout << "Enter Radar Detection Range (km): ";
    cin >> radarRange;

    Radar radar(radarRange);
    Missile missile(150); // missile range fixed at 150 km

    int choice;

    do {
        cout << "\n\n1. Add Aircraft";
        cout << "\n2. Detect Aircraft";
        cout << "\n3. Launch Missile";
        cout << "\n4. Show All Aircraft";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            int speed, distance, type;

            cout << "\nChoose Aircraft Type:";
            cout << "\n1. Fighter Jet";
            cout << "\n2. Drone";
            cout << "\n3. Bomber";
            cout << "\nEnter type: ";
            cin >> type;

            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Speed (km/h): ";
            cin >> speed;
            cout << "Enter Distance (km): ";
            cin >> distance;

            if (type == 1)
                aircraftList.push_back(new FighterJet(name, speed, distance));
            else if (type == 2)
                aircraftList.push_back(new Drone(name, speed, distance));
            else if (type == 3)
                aircraftList.push_back(new Bomber(name, speed, distance));

            cout << "Aircraft Added Successfully!\n";
        }

        else if (choice == 2) {
            for (auto a : aircraftList) {
                radar.detect(a);
            }
        }

        else if (choice == 3) {
            for (auto a : aircraftList) {
                if (radar.detect(a)) {
                    missile.launch(a);
                }
            }
        }

        else if (choice == 4) {
            for (auto a : aircraftList) {
                a->showType();
                a->showStatus();
            }
        }

    } while (choice != 5);

    cout << "\nExiting System...\n";

    return 0;
}