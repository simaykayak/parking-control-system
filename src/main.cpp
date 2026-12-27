#include "ParkingController.h"
#include <iostream>
#include <string>

using namespace std;

int main()
{
    ParkingController controller;

    string line;

    cout << "===== SMART PARKING CONTROL SYSTEM =====" << endl;
    cout << "Welcome to the parking control system." << endl;
    cout << "Type STATUS to see system information." << endl;
    cout << "Type QUIT to exit the program." << endl;

    while (true)
    {
        cout << "Enter command: ";

        if (!getline(cin, line))
        {
            break;
        }

        if (controller.execute(line) == false)
        {
            break;
        }
    }

    cout << "Program terminated." << endl;

    return 0;
}