#include "vectors.h"
#include "Vectors.h"
#include <fstream>
#include <cstdlib>
#include <cstdio> // for popen
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

#define linea "************************\n" 
const double PI = 3.14159265358979323846;
const double g = 9.8; // gravity constant
const double time_interval = 0.5;
const double deltaTime = 0.1; // Time step for simulation

// Function prototypes
double Displacement(double x_initial, double x_final);
double changeInTime(double finalTime, double initialTime);
double Speed(double distance, double time);
double degreesToRadians(double degrees);
double Position();
double Velocity();
double Acceleration();
void simulateMotion(double mass, double initialVelocityX, double initialVelocityY, 
                    double initialPositionX, double initialPositionY, 
                    const vector<Vectors>& forces, double duration);
void plotGraph(const string& dataFile, const string& title, const string& xLabel, const string& yLabel);
void plotVectors(const vector<Vectors>& vectors);
void pressEnter();




int main() {
    double velocity, position, acceleration;
    int choice, fun;

    do {
        cout << endl;
        cout << linea << "*** MAIN MENU ***\n" << linea;
        cout << "\n1. Velocity"
             << "\n2. Position"
             << "\n3. Acceleration"
             << "\n4. Vectors"
             << "\n5. Forces Simulation"
             << "\n0. Exit\n"
             << linea << "Choose function: ";
        cin >> fun;

        switch (fun) {
            case 0:
                cout << "Exiting program";
                break;
            case 1:
                velocity = Velocity();
                cout << "Velocity: " << velocity << endl;
                break;
            case 2:
                position = Position();
                cout << "Position: " << position << endl;
                break;
            case 3:
                acceleration = Acceleration();
                cout << "Acceleration: " << acceleration << endl;
                break;
            case 4:
                // Assuming vecFunction() manages vector operations
                vecFunction();
                break;
            case 5: {
                double mass, initialVelocityX, initialVelocityY, initialPositionX, initialPositionY, duration;
                int numForces;
                cout << "Enter object mass (kg): ";
                cin >> mass;
                cout << "Enter initial velocity (X and Y components) in m/s: ";
                cin >> initialVelocityX >> initialVelocityY;
                cout << "Enter initial position (X and Y components) in m: ";
                cin >> initialPositionX >> initialPositionY;
                cout << "Enter simulation duration (s): ";
                cin >> duration;

                cout << "Enter number of forces to apply: ";
                cin >> numForces;
                vector<Vectors> forces(numForces);
                for (int i = 0; i < numForces; i++) {
                    double magnitude, angle;
                    cout << "Enter magnitude (N) and angle (degrees) for force " << i + 1 << ": ";
                    cin >> magnitude >> angle;
                    forces[i].setMagnitude(magnitude);
                    forces[i].setAngle(angle);
                }

                simulateMotion(mass, initialVelocityX, initialVelocityY, initialPositionX, initialPositionY, forces, duration);
                break;
            }



			}
            default:
                cout << "Invalid option. Try again.\n";
        }
        cin.ignore();
    } while (fun != 0);

    return 0;
}

void simulateMotion(double mass, double initialVelocityX, double initialVelocityY, 
                    double initialPositionX, double initialPositionY, 
                    const vector<Vectors>& forces, double duration) {

    double velocityX = initialVelocityX;
    double velocityY = initialVelocityY;
    double positionX = initialPositionX;
    double positionY = initialPositionY;

    for (double time = 0; time <= duration; time += deltaTime) {
        Vectors::setSumX(0); // Reset sums for each time step
        Vectors::setSumY(0);
        double netForceMagnitude = Vectors::sumVector(forces);
        double netForceAngle = Vectors::angleofResultant(Vectors::getsumX(), Vectors::getsumY());

        // Calculate accelerations
        double accelerationX = Vectors::getsumX() / mass;
        double accelerationY = Vectors::getsumY() / mass;

        // Update velocity and position
        velocityX += accelerationX * deltaTime;
        velocityY += accelerationY * deltaTime;
        positionX += velocityX * deltaTime;
        positionY += velocityY * deltaTime;

        // Output simulation status
        cout << "Time: " << time << " s\n";
        cout << "Position: (" << positionX << ", " << positionY << ") m\n";
        cout << "Velocity: (" << velocityX << ", " << velocityY << ") m/s\n";
        cout << "Net Force Magnitude: " << netForceMagnitude << " N\n";
        cout << "Net Force Angle: " << netForceAngle << " degrees\n\n";
    }
}

double Displacement(double  x_initial, double x_final){
	return x_final - x_initial;
	
}

double changeInTime(double final_T, double initial_T){
	return final_T -  initial_T;
}

double Speed(double distance, double time){
	return distance / time;
}
//convert degrees to radians
double degreesToRadians(double degrees){
	return degrees * (PI / 180);
	
}
double timeFlight(double Vi, double angle){
	angle = degreesToRadians(angle);
	return (2 * Vi * sin(angle) / g);
	
}
double Position(){
	double Vi, Vf, Xi, T, a, angle; //Initial velocity, Final velocity, initial position, final positon, time, intial time, angle,  and acceleration variables
	int choice, choice2;
	double positionF = -1, position;
	cout << "Choose position function \n"
		 << "1. Final Position\n"
		 << "2. Projectile position\n";
	cin >> choice;
	ofstream dataFile("position_data.dat"); // File for gnuplot data
	switch (choice){
		case 1: //Final position 
			cout << "Choose Final position function \n"
				 << "1. Given initial position, initial velocity and final velocity, aswell as time taken. \n"
				 << "2. Given intial position, time, acceleration, and intial velocity\n";
				 cin >> choice2;
			switch (choice2){
			
				case 1:
	
					cout << "\nEnter initial position: ";
					cin >> Xi;
					cout << "\nEnter initial velocity: ";
					cin >> Vi;
					cout << "\nEnter final velocity ";
					cin >> Vf;
					cout << "\nEnter time";
					cin >> T;
					//Calculate
					positionF = Xi + ((Vi + Vf) * 0.5 * T); //X - initial position = time * (Final velocity + Intial velocity ) / 2
					
					for (double t = 0.0; t <= T; t += time_interval){
						position = Xi + ((Vi + Vf) * 0.5 * t);
						dataFile << t << " " << position << endl; //Store data for graph
					}
					break;
						
				case 2: 
					cout << "Enter intial position, time, acceleration, and intial velocity";
					cin >> Xi;
					cin >> T;
					cin >> a;
					cin >> Vi;
					//Calculate
					positionF = (Vi*T) + (a * pow(T, 2)/2) + Xi; 
					for (double t = 0.0; t <= T; t += time_interval) {
                        position = (Vi * t) + (0.5 * a * pow(t, 2)) + Xi;
                        dataFile << t << " " << position << endl;  // Store data for graph
                    }
					
					break;
				default: 
					cout << "invalid input, try again\n";
					break;
				};
				
		break;
		
		case 2:  // Find Projectile motion position give time and intial velocity
			cout << "Enter intial velocity: ";
			cin >> Vi;
			cout << "\nEnter angle in degrees: ";
			cin >> angle;
			
			T = timeFlight(Vi, angle);
			angle = degreesToRadians(angle);
			//use position function using radians converted
			positionF = ((pow(Vi, 2) / g) * (sin(2 * angle)));

	
			for (double t = 0.0; t<= T; t += time_interval){
				double x = Vi * cos(angle) * t; //Horizontal position
				double y = Vi * sin(angle) * t - 0.5 * g * pow(t, 2); //Vertical position (projectile motion)
				dataFile << x << " " << y << endl; //Store x and y for the graph
 			}
		break;
			
		default:
			cout << "Invalid input, try again. \n";
			break;
	}
	dataFile.close();

    // Plotting the position graph using gnuplot
    plotGraph("position_data.dat", "Position vs Time", "Time (s)", "Position (m)");
	return positionF;
	
}



// The velocity func{tion given time and displacement
double Velocity() {
	double Vi, Vf, Xi,Xf, T, Ti,Tf, a; //Initial velocity, Final velocity, initial position, final positon, time, intial time, and final time variables
	int choice;
	double velocity = -2;
	cout << "Choose velocity function \n"
		 << "1. Given initial x and final x, aswell is intial time and final time. \n"
		 << "2. Median velocity\n"
		 << "3. Initial velocity\n"
		 << "4. Final velocity\n"
		 << "5. Velocity given acceleration and initial velocity aswell as time\n"
		 << "6. Velocity time graph\n";
	
	cin >> choice;
	switch (choice){
		case 1:{
		
			cout << "Enter intial x and then final x";
			cin >> Xi;
			cin >> Xf;
			cout << "Xi:" << Xi  << " and Xf: " << Xf; 
			cout << "\nEnter intial time and then final time";
			cin >> Ti;
			cin >> Tf;
			velocity = Displacement(Xi, Xf) / changeInTime(Ti, Tf);
			break;
		}
		case 2: {
			cout << "Enter initial velocity and final velocity";
			cin >> Vi;
			cin >> Vf;
			velocity = (Vi + Vf) / 2;
			break;
		}
		case 3: 
		initialVelocity();
		break;
		case 4:{
			cout << "Enter initial velocity: ";
			cin >> Vi;
			cout << "Enter time at that instant: ";
			cin >> T;
			velocity = Vi - (g * T);
			break;
		}
		case 5: {
			cout << "Enter initial velocity: ";
			cin >> Vi;
			cout << "Enter time: ";
			cin >> T;
			cout << "Enter acceleration: ";
			cin >> a;
			velocity = Vi  + (a * T);
			break;
		}
		case 6:{
			ofstream dataFile("velocity_data.dat");
			cout << "Enter initial velocity: ";
			cin >> Vi;
			cout << "Enter total time: ";
			cin >> T;
			cout << "Enter acceleration: ";
			cin >> a;
			
			for(double t = 0.0; t <= T; t+= time_interval){
				double current_velocity = Vi + (a * t);
				dataFile << t << " " << current_velocity << endl;
			} 
			dataFile.close();
			
			plotGraph("velocity_data.dat", "Velocity vs Time", "Time (s)", "Velocity (m/s)");
			break;
		}
		default:
			velocity = -1;
	}
	
	
	return velocity;
}

double initialVelocity(){
	int choice;

    do {
        cout << "\nInitial Velocity Calculator Menu:\n";
        cout << "1. Calculate from final velocity and time\n";
        cout << "2. Calculate from displacement and time\n";
        cout << "3. Calculate from final velocity and displacement\n";
        cout << "4. Calculate projectile motion components\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                calcFromFinalVelocityAndTime();
                break;
            case 2:
                calcFromDisplacementAndTime();
                break;
            case 3:
                calcFromFinalVelocityAndDisplacement();
                break;
            case 4:
                calcProjectileComponents();
                break;
            case 5:
                cout << "Exiting the program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 5);
}



void calcFromFinalVelocityAndTime() {
    double v, a, t;
    cout << "Enter the final velocity (m/s): ";
    cin >> v;
    cout << "Enter the acceleration (m/s^2): ";
    cin >> a;
    cout << "Enter the time (s): ";
    cin >> t;
    double v0 = v - a * t;
    cout << "Initial velocity is: " << v0 << " m/s" << endl;
}

void calcFromDisplacementAndTime() {
    double d, a, t;
    cout << "Enter the displacement (m): ";
    cin >> d;
    cout << "Enter the acceleration (m/s^2): ";
    cin >> a;
    cout << "Enter the time (s): ";
    cin >> t;
    double v0 = (d / t) - (0.5 * a * t);
    cout << "Initial velocity is: " << v0 << " m/s" << endl;
}

void calcFromFinalVelocityAndDisplacement() {
    double v, a, d;
    cout << "Enter the final velocity (m/s): ";
    cin >> v;
    cout << "Enter the acceleration (m/s^2): ";
    cin >> a;
    cout << "Enter the displacement (m): ";
    cin >> d;
    double v0 = sqrt(v * v - 2 * a * d);
    cout << "Initial velocity is: " << v0 << " m/s" << endl;
}

void calcProjectileComponents() {
    double v0, angle;
    cout << "Enter the initial velocity (m/s): ";
    cin >> v0;
    cout << "Enter the angle of projection (degrees): ";
    cin >> angle;
    double radians = angle * PI / 180.0;  // Convert degrees to radians
    double v0x = v0 * cos(radians);         // Horizontal component
    double v0y = v0 * sin(radians);         // Vertical component
    cout << "Horizontal component of initial velocity: " << v0x << " m/s" << endl;
    cout << "Vertical component of initial velocity: " << v0y << " m/s" << endl;
}



double Acceleration(){
	double Vf, Vi, time;
	
	int choice;
	double acceleration = -1;
	cout << "Choose acceleration function \n"
		 << "1. Normal Definiton\n"
		 << "2. Given force vectors:\n";
	cin >> choice;
	switch (choice){
		case 1:
			cout << "Enter Final Velocity: ";
			cin >> Vf;
			cout << "Enter initial velocity: ";
			cin >> Vi;
			cout << "Enter time: ";
			cin >> time ;
			acceleration = (Vf - Vi) / time;		
			break;
		// Given force vectors

	}
	return acceleration;
}




double Measurement(){

	int choice;
	long double L = 0;
	do{
	cout << "Choose your unit of measurement" << "\n"
		 << "1 for kilometers" << "\n"
		 << "2 for feet" << "\n"
		 << "3 for inches" << "\n"
		 << "4 for minutes" << "\n"
		 << "5 for hours" << " \n";
	cin >> choice;
	}while(choice < 6);
	
	cout << "Enter the measurement: ";
    cin >> L;
	switch (choice){
		case 1:
			cin >> L;
			L = L * 1000;
			cout << "Your data is " << L << "m\n";
			break;
		case 2:
			cout << "Your data is " << L << "ft\n";
			L = L* 0.3048;
			cout << "Your data is now" << L << "m\n";
			break;
		case 3:
			cout << "Your data is " << L << "in\n";
			L = L * 0.0254;
			cout << "Your data is now" << L << "m\n";
			
			break;
		case 4:
			cout << "Your data is " << L << "minutes\n";
			L = L * 60;
			cout << "Your data is now" << L << "s\n";
			break;
		case 5:
			cout << "Your data is " << L << "h\n";
			L = L * 3600;
			cout << "Your data is now" << L << "s\n";
			break;			
		default: 
			cout << "Uknown unit of measurement" << "\n"
				 << "Try again.";
			Measurement();			
		}
	return L;
	}




//Count significantg figures function

//Vectors function

Vectors vecFunction(){
	int choice;
	double magnitude, angle;
				
	vector<Vectors> vectorList;
	system("cls");
	do{
	vectorList.clear(); //clear elements present in vector
	cout << linea
		 <<"*** MENU VECTORES ***\n"
		 << linea;
		 
	cout << "\n1. Components"
		 << "\n2. Resultant of sum"
		 <<"\n0. Exit\n"
		 << linea
		 << "\nChoose function: ";
		 cin >> choice;
		 
		 switch(choice){
		 	case 1:{
			magnitude = setMagnitude();
			angle = setAngle();
			Vectors c(magnitude, angle);
			cout << "\nComponent x: " << c.componentX();
			cout << "\nComponent y: " << c.componentY();
			vectorList.push_back(c);
			plotVectors(vectorList);
			pressEnter();
			return c;
		 	break;
		 	}
		 	case 2:{
			int coun = 0;
			bool choice = true;
			do{
			
				cout<< "Enter vector " << coun + 1 << ":";
				//How to add vectors class objects to vector lists?
				vectorList.push_back(Vectors(setMagnitude(),setAngle()));
				coun++;
				cout<< "\nEnter 0 to stop, 1 to continue.\n";
				cin >> choice;
				
			}while(choice);

			magnitude = Vectors::sumVector(vectorList);
			cout << "\nMagnitude of resultant vector: " << magnitude;

			double sumX, sumY;
			
			sumX = Vectors::getsumX();
			sumY = Vectors::getsumY();
			angle = Vectors::angleofResultant(sumX,sumY);
			cout << "\nAngle of resultant vector: " << angle;

			cout << "\nGraph of vector: \n";
			plotVectors(vectorList);
			Vectors resultant(magnitude, angle);
			pressEnter();
			return resultant;
			break;
			}
			default:
		 		cout << "Invalid option. Try again\n";
			}
	}while(choice);
}

double setMagnitude(){
	double magnitude;
	cout << "\nEnter magnitude: ";
	cin >> magnitude;
	return magnitude;
}
double setAngle(){
	double angle;
	cout << "\nEnter angle: ";
	cin >> angle;
	return angle;
}



void pressEnter(){
	cout << "\nPress Enter to continue\n";
	cin.ignore();
}


//gunplot for physics 
//how to use for vectors?
void plotGraph(const std::string& dataFile, const std::string& title, const std::string& xLabel, const std::string& yLabel) {
    std::string gnuplotCommand = 
        "gnuplot -persist -e \"set title '" + title + "'; "
        "set xlabel '" + xLabel + "'; "
        "set ylabel '" + yLabel + "'; "
        "plot '" + dataFile + "' with lines; pause 5\"";  // Keep the plot window open until 5 seconds pass

    system(gnuplotCommand.c_str());
}


//***Pure chatgpt***
// Function to plot vectors using _popen for Windows
void plotVectors(const vector<Vectors>& vectors) {
    FILE* gnuplotPipe = _popen("gnuplot -persistent", "w");

    if (gnuplotPipe) {
        double sumX = 0, sumY = 0;

        // Start writing commands to gnuplot
        fprintf(gnuplotPipe, "set title 'Vector Plot'\n");
        fprintf(gnuplotPipe, "set grid\n");
        fprintf(gnuplotPipe, "set xrange [-10:10]\n");
        fprintf(gnuplotPipe, "set yrange [-10:10]\n");

        // Plot individual vectors
        for (size_t i = 0; i < vectors.size(); ++i) {
            double x = vectors[i].componentX();
            double y = vectors[i].componentY();
            
            // Accumulate for resultant vector
            sumX += x;
            sumY += y;

            // Plot each vector in red
            fprintf(gnuplotPipe, "set arrow from 0,0 to %f,%f nohead lc rgb 'red' lw 2\n", x, y);
        }

        // Plot the resultant vector in blue
        fprintf(gnuplotPipe, "set arrow from 0,0 to %f,%f nohead lc rgb 'blue' lw 2\n", sumX, sumY);

        // Trigger the plot with a dummy plot command
        fprintf(gnuplotPipe, "plot [-10:10] [-10:10] 0\n");
        fflush(gnuplotPipe); // Ensure everything is sent to gnuplot

        // Close the pipe to gnuplot
        _pclose(gnuplotPipe);

        cout << "Resultant vector components: (" << sumX << ", " << sumY << ")\n";
    } else {
        cout << "Error: Could not open pipe to gnuplot." << endl;
    }


	
}