#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 1. Vehicle Types
enum VehicleType { BIKE, CAR, TRUCK };

// 2. Vehicle Class
class Vehicle {
public:
    string licensePlate;
    VehicleType type;

    Vehicle(string plate, VehicleType t) {
        licensePlate = plate;
        type = t;
    }
};

// 3. Parking Spot Class
class ParkingSpot {
public:
    int spotNumber;
    VehicleType allowedType;
    bool isOccupied;
    string parkedPlate;

    ParkingSpot(int num, VehicleType type) {
        spotNumber = num;
        allowedType = type;
        isOccupied = false;
        parkedPlate = "";
    }
};

// 4. Parking Lot System Class
class ParkingLot {
private:
    vector<ParkingSpot> spots;

public:
    // Add a spot to the lot
    void addSpot(int spotNumber, VehicleType type) {
        spots.push_back(ParkingSpot(spotNumber, type));
    }

    // Park a vehicle
    bool parkVehicle(Vehicle v) {
        for (int i = 0; i < spots.size(); i++) {
            if (!spots[i].isOccupied && spots[i].allowedType == v.type) {
                spots[i].isOccupied = true;
                spots[i].parkedPlate = v.licensePlate;
                cout << "Parked " << v.licensePlate << " at Spot #" << spots[i].spotNumber << endl;
                return true;
            }
        }
        cout << "No spot available for " << v.licensePlate << endl;
        return false;
    }

    // Remove a vehicle and calculate flat fee
    void removeVehicle(string licensePlate, int hours) {
        for (int i = 0; i < spots.size(); i++) {
            if (spots[i].isOccupied && spots[i].parkedPlate == licensePlate) {
                spots[i].isOccupied = false;
                spots[i].parkedPlate = "";
                
                int rate = (spots[i].allowedType == BIKE) ? 20 : 
                           (spots[i].allowedType == CAR)  ? 50 : 100;
                
                cout << "Vehicle " << licensePlate << " exited Spot #" << spots[i].spotNumber 
                     << ". Total Fee: INR " << (rate * hours) << endl;
                return;
            }
        }
        cout << "Vehicle " << licensePlate << " not found!" << endl;
    }
};

// 5. Main Function
int main() {
    ParkingLot lot;

    // Setup 3 spots
    lot.addSpot(1, BIKE);
    lot.addSpot(2, CAR);
    lot.addSpot(3, TRUCK);

    // Create vehicles
    Vehicle v1("BR-01-1111", BIKE);
    Vehicle v2("BR-01-2222", CAR);
    Vehicle v3("BR-01-3333", CAR);

    // Test parking
    lot.parkVehicle(v1); // Succeeds (Spot 1)
    lot.parkVehicle(v2); // Succeeds (Spot 2)
    lot.parkVehicle(v3); // Fails (No free CAR spot)

    cout << "---" << endl;

    // Test exit (parked for 3 hours)
    lot.removeVehicle("BR-01-2222", 3);

    // Retry parking v3
    lot.parkVehicle(v3); // Succeeds (Spot 2 is now free)

    return 0;
}
