//vectors.h
#ifndef VECTORS_H
#define VECTORS_H

#include <iostream>
#include <cmath>
#include <vector>
//2d Representation of vector
//Version 3
class Vectors{
    //Fields
    double R, angleR;
    public:
     static double sumRx, sumRy;
    //Constructor to initialize the vector
    Vectors(double mag, double ang) : R(mag), angleR(ang){};
    //Functions
    double componentX() const;
    double componentY() const;
    static double sumVector(const std::vector<Vectors>& vectorList); // Sum vectors
    static double angleofResultant(double sumX, double sumY);
    //Method to convert degrees to radians
    static double degreesToRadians(double degrees);



    //Setters
    void setMagnitude(double magnitude){ R = magnitude; }
    void setAngle (double angle) {angleR = angle; }

    static void setSumY(double y){ sumRy = y; }

    
    static void setSumX(double x){ sumRx = x; }

    //Getters

    
    double getMagnitude() const{
        return R;
    }
    double getAngle() const{
        return angleR;
    }
    static double getsumX(){
        return sumRx;
    }
    static double getsumY(){
        return sumRy;
    }
};
#endif