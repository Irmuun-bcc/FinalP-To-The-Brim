#pragma once

class Beer {
public:
    Beer();

    double getFlowRate() const;
    void setFlowRate(double mlPerSecond);

    // Returns how much to add to glass
    double computePourAmount(double hingeAngleDeg, double deltaTimeSec) const;

private:
    double flowRate;
};
