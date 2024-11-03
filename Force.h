#include "vectors.h"

class Force {
    Vectors forceVector;

public:
    Force(double magnitude, double angle) : forceVector(magnitude, angle) {}

    double getXComponent() const { return forceVector.componentX(); }
    double getYComponent() const { return forceVector.componentY(); }
};

class Friction : public Force {
public:
    Friction(double coefficient, double normalForce)
        : Force(coefficient * normalForce, 180) {} // Friction opposes motion
};

class Tension : public Force {
public:
    Tension(double magnitude, double angle) : Force(magnitude, angle) {}
};
