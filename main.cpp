#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include "HingeAngle.h"

using namespace std;

int main() {
    cout << "----- To The Brim — Hinge Angle Reader -----" << endl;
    cout << "Reading MacBook lid angle. Press Ctrl+C to stop." << endl;
    cout << endl;

    HingeAngle sensor;

    if (!sensor.isAvailable()) {
        cerr << "Error: device motion sensor not available on this machine." << endl;

        return 1;
    }

    cout << "Sensor ready. Tilt your MacBook screen to see the angle change." << endl;
    cout << endl;

    while (true) {
        double angle = sensor.readAngle();

        if (angle <= -900.0) {
            cout << "Waiting for sensor data..." << endl;
        } else {
            cout << "\rHinge angle: " << fixed << setprecision(1) << angle << " deg   " << flush;
        }

        this_thread::sleep_for(chrono::milliseconds(100));
    }

    return 0;
}
