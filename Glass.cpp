#include "Glass.h"
#include <iostream>

using namespace std;

Glass::Glass() : capacity(500.0), fillLevel(0.0), type("Pint") {}

Glass::Glass(double capacityMl, const string& t) : capacity(capacityMl), fillLevel(0.0), type(t) {}

double Glass::getCapacity() const { return capacity; }
double Glass::getFillLevel() const { return fillLevel; }
string Glass::getType() const { return type; }
bool Glass::isFull() const { return fillLevel >= capacity; }
bool Glass::isEmpty() const { return fillLevel <= 0.0; }

// TODO:
void Glass::fill(double amountMl) {
    (void)amountMl;
    cout << "[Glass::fill] not yet implemented" << endl;
}

// TODO:
void Glass::empty() {
    fillLevel = 0.0;
}

// TODO: Draws ASCII glass
void Glass::display() const {
    cout << "[Glass::display] not yet implemented" << endl;
}
