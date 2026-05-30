#include "Beer.h"
#include <iostream>

Beer::Beer() : flowRate(50.0) {}

double Beer::getFlowRate() const { return flowRate; }
void Beer::setFlowRate(double mlPerSecond) { flowRate = mlPerSecond; }

// TODO: Pour Rate
double Beer::computePourAmount(double hingeAngleDeg, double deltaTimeSec) const {
    (void)hingeAngleDeg;
    (void)deltaTimeSec;

    return 0.0;
}
