#pragma once

class HingeAngle {
public:
    HingeAngle();
    ~HingeAngle();

    // Returns the current hinge/lid angle in degrees.
    // Negative pitch = screen tilting toward you (lid opening).
    // Returns -999.0 if sensor data is unavailable.
    double readAngle();

    bool isAvailable();

private:
    void* impl;
};
