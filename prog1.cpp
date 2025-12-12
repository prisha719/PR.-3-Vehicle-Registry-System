#include <iostream>

using namespace std;

class Vehicle
{
protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;
    Vehicle()
    {
        vehicleID = 0;
        manufacturer = "";
        model = "";
        year = 0;
        totalVehicles++;
    }
    Vehicle(int v_ID, string v_mfg, string v_mdl, int v_year)
    {
        vehicleID = v_ID;
        manufacturer = v_mfg;
        model = v_mdl;
        year = v_year;
        totalVehicles++;
    }
    virtual ~Vehicle()
    {
        totalVehicles--;
    }

    void setVehicleID(int id)
    {
        vehicleID = id;
    }
    void setManufacturer(string mfg)
    {
        manufacturer = mfg;
    }
    void setModel(string mdl)
    {
        model = mdl;
    }
    void setYear(int yr)
    {
        year = yr;
    }

    int getVehicleID()
    {
        return vehicleID;
    }

    virtual void displayVehicle()
    {
        cout << "Vehicle ID: " << vehicleID << endl;
        cout << "Vehicle Manufacturer: " << manufacturer << endl;
        cout << "Vehicle Model: " << model << endl;
        cout << "Vehicle Year: " << year << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle
{
protected:
    string fuelType;

public:
    Car()
    {
        fuelType = "";
    }

    Car(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel)
        : Vehicle(v_id, v_mfg, v_mdl, v_yr)
    {
        fuelType = fuel;
    }

    void displayVehicle()
    {
        Vehicle::displayVehicle();
        cout << "Fuel: " << fuelType << endl;
    }
};

class ElectricCar : public Car
{
protected:
    int battery_capacity;

public:
    ElectricCar() : Car()
    {
        battery_capacity = 0;
    }

    ElectricCar(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel, int battery)
        : Car(v_id, v_mfg, v_mdl, v_yr, fuel)
    {
        battery_capacity = battery;
    }

    void displayVehicle()
    {
        Car::displayVehicle();
        cout << "Battery: " << battery_capacity << " kWh" << endl;
    }
};

class Aircraft
{
protected:
    int flight_range;

public:
    Aircraft()
    {
        flight_range = 0;
    }

    Aircraft(int f_range)
    {
        flight_range = f_range;
    }
};

class FlyingCar : public Car, public Aircraft
{
public:
    FlyingCar() : Car(), Aircraft() {}

    FlyingCar(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel, int range)
        : Car(v_id, v_mfg, v_mdl, v_yr, fuel), Aircraft(range) {}

    void displayVehicle()
    {
        Car::displayVehicle();
        cout << "Flight Range: " << flight_range << endl;
    }
};

class SportsCar : public ElectricCar
{
    int topSpeed;

public:
    SportsCar() : ElectricCar()
    {
        topSpeed = 0;
    }

    SportsCar(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel, int battery, int speed)
        : ElectricCar(v_id, v_mfg, v_mdl, v_yr, fuel, battery)
    {
        topSpeed = speed;
    }

    void displayVehicle()
    {
        ElectricCar::displayVehicle();
        cout << "Top Speed: " << topSpeed << endl;
    }
};

class Sedan : public Car
{
public:
    Sedan() : Car() {}
    Sedan(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel)
        : Car(v_id, v_mfg, v_mdl, v_yr, fuel) {}
};

class SUV : public Car
{
public:
    SUV() : Car() {}
    SUV(int v_id, string v_mfg, string v_mdl, int v_yr, string fuel)
        : Car(v_id, v_mfg, v_mdl, v_yr, fuel) {}
};

class VehicleRegistry
{
private:
    Vehicle vehicles[100];
    int count;

public:
    VehicleRegistry()
    {
        count = 0;
    }

    void addVehicle(Vehicle v)
    {
        if (count < 100)
        {
            vehicles[count] = v;
            count++;
            cout << endl
                 << "Vehicle added!" << endl;
        }
    }

    void displayAllVehicles()
    {
        if (count == 0)
        {
            cout << endl
                 << "No vehicles." << endl;
            return;
        }

        for (int i = 0; i < count; i++)
        {
            vehicles[i].displayVehicle();
            cout << endl;
        }
    }

    void searchById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (vehicles[i].getVehicleID() == id)
            {
                vehicles[i].displayVehicle();
                cout << endl;
                return;
            }
        }
        cout << endl
             << "Vehicle not found!!!" << endl;
    }
};

int main()
{
    VehicleRegistry registry;
    int choice;

    do
    {
        cout << endl
             << "-- -- -- -- Vehicle Registry Menu -- -- -- --" << endl;
        cout << "1 for Add Vehicle" << endl;
        cout << "2 for View All Vehicles" << endl;
        cout << "3 for Search by ID" << endl;
        cout << "4 for Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int type;
            cout << "Select Type: " << endl;
            cout << "1.Car" << endl
                 << "2.Electric" << endl
                 << "3.Flying" << endl
                 << "4.Sports" << endl
                 << "5.Sedan" << endl
                 << "6.SUV" << endl;
            cin >> type;

            int id, year, bat, range, speed;
            string mfg, mdl, fuel;

            cout << "ID: ";
            cin >> id;
            cout << "Manufacturer: ";
            cin >> mfg;
            cout << "Model: ";
            cin >> mdl;
            cout << "Year: ";
            cin >> year;

            switch (type)
            {
            case 1:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(Car(id, mfg, mdl, year, fuel));
                break;

            case 2:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Battery: ";
                cin >> bat;
                registry.addVehicle(ElectricCar(id, mfg, mdl, year, fuel, bat));
                break;

            case 3:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Range: ";
                cin >> range;
                registry.addVehicle(FlyingCar(id, mfg, mdl, year, fuel, range));
                break;

            case 4:
                cout << "Fuel: ";
                cin >> fuel;
                cout << "Battery: ";
                cin >> bat;
                cout << "Top Speed: ";
                cin >> speed;
                registry.addVehicle(SportsCar(id, mfg, mdl, year, fuel, bat, speed));
                break;

            case 5:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(Sedan(id, mfg, mdl, year, fuel));
                break;

            case 6:
                cout << "Fuel: ";
                cin >> fuel;
                registry.addVehicle(SUV(id, mfg, mdl, year, fuel));
                break;

            default:
                cout << "Invalid Type!!!" << endl;
            }
            break;
        }

        case 2:
            registry.displayAllVehicles();
            break;

        case 3:
        {
            int id;
            cout << endl
                 << "Enter ID: ";
            cin >> id;
            cout << endl;
            registry.searchById(id);
            break;
        }

        case 4:
            cout << "Exiting." << endl;
            break;

        default:
            cout << "Invalid choice!!!" << endl;
        }
    } while (choice != 4);

    return 0;
}