#pragma once

class Foam {
public:
    Foam();

    double getLevel() const;
    void addFoam(double amount);
    void settle(double deltaTimeSec);
    bool hasOverflowed() const;

private:
    double level;
    static constexpr double MAX_LEVEL = 50.0;
};
