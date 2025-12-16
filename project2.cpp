#include <iostream>
#include <stdlib.h>
#include <ctime>
#include <windows.h>
#include "libs/loginacc.h"
#include "libs/register.h"

using namespace std;

// --- NEW POLYMORPHIC BASE CLASS ---
class VehicleType
{
public:
    virtual float calculateFair(float dist) = 0; // Pure Virtual Function
    virtual ~VehicleType() {}
};

// --- DERIVED CLASSES FOR POLYMORPHISM ---
class MotoType : public VehicleType
{
    float calculateFair(float dist) override
    {
        return (dist > 0 && dist <= 2) ? 40 : dist * 15;
    }
};

class UberMiniType : public VehicleType
{
    float calculateFair(float dist) override
    {
        return (dist > 0 && dist <= 2) ? 50 : dist * 25;
    }
};

class UberGoType : public VehicleType
{
    float calculateFair(float dist) override
    {
        return (dist > 0 && dist <= 2) ? 80 : dist * 30;
    }
};

class Account : public Register, public login
{
    char x;
    float wallet;

public:
    int setLogInSignUp()
    {
        system("COLOR d0");
    input:
        cout << "\t\t\t\t\t|------------------------------------------------------|" << endl;
        cout << "\t\t\t\t\t|                      UBER                            | " << endl;
        cout << "\t\t\t\t\t|------------------------------------------------------|" << endl;
        cout << "\t\t\t\t\t|       Press L for Login or S for Sign up             |" << endl;
        cout << "\t\t\t\t\t|------------------------------------------------------|" << endl;
        cout << "\t\t\t\t\t|";
        cin >> x;
        if (x == 's' || x == 'S')
        {
            Register::set_name();
            Register::set_age();
            Register::set_email();
            Register::set_password();
        }
        else if (x == 'l' || x == 'L')
        {
        check:
            login::setlogin_email();
            login::setlogin_password();
            if (login::getlogin_email() == Register::get_email() && login::getlogin_password() == Register::get_password())
            {
                cout << "\t\t\t\t\t|-------------------Login successfuly!-----------------| " << endl;
            }
            else
            {
                cout << "\t\t\t\t\t|----------       Wrong id or password!      ----------|" << endl;
                Beep(2000, 500);
                goto check;
            }
        }
        else
        {
            cout << "\t\t\t\t\t|-------------         Wrong choice              --------------|" << endl;
            goto input;
        }
        return 0;
    }
    void walletamount()
    {
        cout << "\t\t\t\t\t|------------------------------------------------------|" << endl;
        cout << "\t\t\t\t\t|PAID AMOUNT : ";
        cin >> wallet;
    }
    float get_walletamount() { return wallet; }
};

class Ride : public Account
{
    int vehicleChoice;
    float distance, fair;
    string pickup, drop;
    VehicleType *vPtr = nullptr; // Polymorphic Pointer

public:
    int drivers_active() { return rand() % 10 + 1; }
    void set_pickup()
    {
        cout << "\t\t\t\t\t|Enter Pickup Point : ";
        cin >> pickup;
    }
    void set_drop()
    {
        cout << "\t\t\t\t\t|Enter Drop Point:";
        cin >> drop;
    }

    float get_distance()
    {
        distance = rand() % 30 + 0.5;
        return distance;
    }

    void set_vehicle()
    {
        cout << "\t\t\t\t\t|Enter 1 for Moto " << endl;
        cout << "\t\t\t\t\t|Enter 2 for Uber Mini " << endl;
        cout << "\t\t\t\t\t|Enter 3 for Uber Go " << endl;
        cout << "\t\t\t\t\t|";
        cin >> vehicleChoice;

        // Polymorphic assignment
        if (vehicleChoice == 1)
            vPtr = new MotoType();
        else if (vehicleChoice == 2)
            vPtr = new UberMiniType();
        else if (vehicleChoice == 3)
            vPtr = new UberGoType();
    }

    float get_fair()
    {
        if (vPtr)
        {
            fair = vPtr->calculateFair(get_distance());
            return fair;
        }
        return 0;
    }

    void current_time()
    {
        time_t curr_time = time(NULL);
        tm *tm_local = localtime(&curr_time);
        cout << "\t\t\t\t\t|Current local time : " << tm_local->tm_hour << ":" << tm_local->tm_min << ":" << tm_local->tm_sec << "\t\t\t       |" << endl;
    }

    void display_ride()
    {
        cout << "\t\t\t\t\t|ACTIVE DRIVERS NEAR YOU : " << drivers_active() << "                           |" << endl;
        cout << "\t\t\t\t\t|TRIP DISTANCE : " << distance << " km                               |" << endl;
        cout << "\t\t\t\t\t|FAIR : " << get_fair() << " pkr                                        |" << endl;
        cout << "\t\t\t\t\t|------------------------------------------------------|" << endl;
        cout << "\t\t\t\t\t|                       RIDE END                       |" << endl;
    }

    float remainingbal() { return get_walletamount() - fair; }

    void feedback()
    {
        int stars;
        cout << "\t\t\t\t\t|HOW WAS YOUR EXPERIENCE (1-5): ";
        cin >> stars;
        cout << "\t\t\t\t\t|YOUR REMAINING AMOUNT : " << remainingbal() << endl;
        delete vPtr; // Clean up polymorphic memory
    }
};

int main()
{
    srand((unsigned)time(0)); // Seed once at start
    Ride U;
    U.set_name("Abdullah");
    U.set_password("abd198");
    U.set_email("abdullah9000@gmail.com");
    U.set_age(19);
    U.setLogInSignUp();
    U.set_pickup();
    U.set_drop();
    U.set_vehicle();
    U.current_time();
    U.display_ride();
    U.walletamount();
    U.feedback();
    return 0;
}