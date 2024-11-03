// vectors.cpp
#include "vectors.h"
//Version 3
const double PI = 3.14159265358979323846;
double Vectors::sumRx = 0.0; //instantiate static memebers
double Vectors::sumRy = 0.0; 
    //convert degrees to radians
    double Vectors::degreesToRadians(double degrees){
        return degrees * (PI / 180);
        
    }

    //Rx component of vector R
    double Vectors::componentX() const{
        double tempAngle = angleR;
        tempAngle = degreesToRadians(tempAngle);
        return R * cos(tempAngle);
    }
    //Ry component of vector R
    double Vectors::componentY() const{
        double tempAngle = angleR;
        tempAngle = degreesToRadians(tempAngle);
        return R * sin(tempAngle);
    }
    //Sum of vectors function
    double Vectors::sumVector(const std::vector<Vectors>& vectorList){ // Sum vectors
        
       double sumX = 0.0, sumY = 0.0;

       for(const auto& vec : vectorList){
        sumX += vec.componentX();
        sumY += vec.componentY();

       }
    Vectors::setSumX(sumX);
    Vectors::setSumY(sumY);
    return sqrt(pow(sumX, 2) + pow(sumY, 2));
    
    }

    //Resultant vector's angle
    double Vectors::angleofResultant(double sumX, double sumY){
        return atan(sumY/sumX) * (180/PI);
    }
    
    
    