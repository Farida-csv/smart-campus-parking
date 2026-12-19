#ifndef VIOLATION_H
#define VIOLATION_H

#include <string>
#include "Fine.h"

using namespace std;

class Violation {
private:
    int violationID;
    string plateNumber;
    string spotID;
    string reason;
    Fine fine;

public:
    Violation(int id, string plate, string spot,
              string r, double amount);

    int getID() const;
    string getPlateNumber() const;
    string getSpotID() const;
    string getReason() const;

    Fine& getFine();

    void displayViolation() const;
};

#endif