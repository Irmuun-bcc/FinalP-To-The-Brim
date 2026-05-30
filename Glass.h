#pragma once
#include <string>

class Glass {
public:
    Glass();
    explicit Glass(double capacityMl, const std::string& type);

    double getCapacity() const;
    double getFillLevel() const;
    std::string getType() const;
    bool isFull() const;
    bool isEmpty() const;

    void fill(double amountMl);
    void empty();
    void display() const;

private:
    double capacity;
    double fillLevel;
    std::string type;
};
