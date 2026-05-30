#include "Foam.h"
#include <iostream>

using namespace std;

Foam::Foam() : level(0.0) {}

double Foam::getLevel() const { return level; }
bool Foam::hasOverflowed() const { return level > MAX_LEVEL; }

// TODO:
void Foam::addFoam(double amount) {
    (void)amount;
    cout << "[Foam::addFoam] not yet implemented" << endl;
}

// TODO:
void Foam::settle(double deltaTimeSec) {
    (void)deltaTimeSec;
}
