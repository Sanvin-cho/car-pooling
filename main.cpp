PROGRAM CODE :
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cctype>
using namespace std;
// BASE CLASS
class User {
protected:
 string name;
 string id;
public:
 // constructor
 User(string n, string p) {
 name = n;
 id = p;
 }
 // getter function for protected data
 string getId() {
 return id;
 }
 string getName() {
 return name;
 }
 // POLYMORPHISM -(display function present in other parts of the code as well)
 virtual void display() = 0;
};
// DERIVED CLASS Passenger from base class user
class Passenger : public User {
public:
 string pickup;
 string destination;
 static int passengerCount;
 int passengerID;
 float distance;
 // constructor for initialization
 Passenger(string n, string id, string loc, string dest, float d) : User(n, id) {
 pickup = loc;
 destination = dest;
 distance = d;
 passengerCount++;
 passengerID = 1000 + passengerCount;
 }
 int getID() {
 return passengerID;
 }
 // SECURITY VALIDATION for ensuring id number is exactly 10 digits
 bool isValid() {
 if (id.length() != 10) return false;
 for (char c : id) {
 if (!isdigit(c)) return false;
 }
 return true;
 }
 // PRICING based on distance
 // less than 1 km flat Rs 30
 // otherwise Rs 20 per km
 float calculateFare() {
 if (distance < 1)
 return 30.0;
 else
 return (distance * 20.0);
 }
 // POLYMORPHISM function overriding
 void display() override {
 cout << "Passenger: " << name
 << " | Pickup: " << pickup
 << " | Destination: " << destination
 << " | Distance: " << fixed << setprecision(3) << distance << " km"
 << " | Fare: Rs " << fixed << setprecision(3) << calculateFare()
 << endl;
 }
};
int Passenger::passengerCount = 0;
// DRIVER CLASS another derived class from user base class
class Driver : public User {
private:
 // STATIC VARIABLE -- so that this is shared among all driver objects
 static int driverCount;
 int driverID;
public:
 // constructor automatically assigns unique ID
 Driver(string n) : User(n, "0000000000") {
 driverCount++;
 driverID = 2384000 + driverCount; // used to generate unique driver IDs
 }
 // POLYMORPHISM override
 void display() override {
 cout << "Allocated Driver: " << name
 << " | Driver ID: " << driverID << endl;
 }
};
int Driver::driverCount = 0;
// MAIN FUNCTION
int main() {
 // DYNAMIC MEMORY ALLOCATION using pointers
 vector<Passenger*> allPassengers;
 // storing rejected passengers separately
 vector<Passenger*> rejected;
 // GROUPING structure each group is a vector of passengers
 vector<vector<Passenger*>> groups;
 char choice;
 // INPUT LOOP allows dynamic number of passengers
 do {
 string name, phone, pickup, destination;
 float distance;
 cin.ignore(); // clear buffer before getline
 cout << "\nEnter Passenger Name: ";
 getline(cin, name);
 cout << "Enter a unique id (10 digits): ";
 cin >> phone;
 cout << "Enter Pickup Location: ";
 cin >> pickup;
 cout << "Enter Destination: ";
 cin >> destination;
 cout << "Enter Distance (km): ";
 cin >> distance;
 // DYNAMIC OBJECT CREATION
 Passenger* p = new Passenger(name, phone, pickup, destination, distance);
 // SECURITY CHECK invalid id rejected
 if (!p->isValid()) {
 cout << "Invalid id number Passenger rejected\n";
 rejected.push_back(p);
 }
 else {
 allPassengers.push_back(p);
 }
 cout << "Add another passenger? y or n: ";
 cin >> choice;
 } while (choice == 'y' || choice == 'Y');
 // grouping with same destination to ensure ride pooling for only same destination
 for (auto p : allPassengers) {
 bool placed = false;
 for (auto &grp : groups) {
 // same destination and max 4 passengers constraint
 if (grp[0]->destination == p->destination && grp.size() < 4) {
 grp.push_back(p);
 placed = true;
 break;
 }
 }
 // if no suitable group found create new group
 if (!placed) {
 vector<Passenger*> newGroup;
 newGroup.push_back(p);
 groups.push_back(newGroup);
 }
 }
 int grpNum = 1;
 // PROCESS EACH GROUP
 for (auto &grp : groups) {
 // CARPOOL RULE -- enforcing minimum 2 passengers single passenger groups will
be rejected
 if (grp.size() < 2) {
 for (auto p : grp) {
 rejected.push_back(p);
 }
 grpNum++;
 continue;
 }
 // longest distance first for efficient routing in picking up the passengers
 sort(grp.begin(), grp.end(),
 [](Passenger* a, Passenger* b) {
 return a->distance > b->distance;
 });
 // AUTOMATIC DRIVER ASSIGNMENT using static ID system
 Driver d("Driver" + to_string(grpNum));
 cout << "\n===== GROUP " << grpNum << " =====\n";
 d.display();
 cout << "\nPassengers in optimized order\n";
 for (int i = 0; i < grp.size(); i++) {
 cout << "Passenger number " << i + 1 << " ";
 grp[i]->display();
 }
 grpNum++;
 }
 // DISPLAY ALL REJECTED PASSENGERS
 if (!rejected.empty()) {
 cout << "\nRejected passengers\n";
 for (auto p : rejected) {
 cout << "Passenger " << p->getID() << " (" << p->getName() << ") rejected\n";
 }
 }
 // MEMORY CLEANUP preventing memory leaks (SAFE: no double delete)
 vector<Passenger*> all;
 all.insert(all.end(), allPassengers.begin(), allPassengers.end());
 all.insert(all.end(), rejected.begin(), rejected.end());
 // remove duplicates before deleting
 sort(all.begin(), all.end());
 all.erase(unique(all.begin(), all.end()), all.end());
 for (auto p : all)
 delete p;
 return 0;
}