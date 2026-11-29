#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <fstream>
#include <iomanip>
#include "gnuplot.cxx"
#include "planet.cxx"
using namespace std;

const string data_dir = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/Data/";
const double EARTH_MASS = 5.9722 * pow(10, 24); // kg, mass of earth
const double JUPITER_MASS = 1.89813 * pow(10, 27); // kg, mass of jupiter
const double AU =  1.495978707 * pow(10, 11); // m, average distance from earth to sun
const double JU = 7.78479 * pow(10,11); //m, average distance from jup to sun, styled in the form of AU
const double YEAR = 31556926;  // s, a year in seconds 
const double MU_ES = GRAV * (EARTH_MASS + SUN_MASS); // standard gravitational parameter of the earth-sun system
const double MU_JS = GRAV * (JUPITER_MASS + SUN_MASS); // sgp of the jup-sun system
const double JUP_E = 0.0489;
const double EAR_E = 0.0167086;

double theta = M_PI_4; // the starting angle of earth, 45 degrees

MathVec Acceleration(Planet plan){ // acceleration in the x direction given a position vector
    double a_x = -(GRAV * SUN_MASS / pow(plan.Radius(), 2)) * sin(plan.Anomaly());
    double a_y = -(GRAV * SUN_MASS / pow(plan.Radius(), 2)) * cos(plan.Anomaly());

    MathVec result(2);
    result.Set(0, a_x);
    result.Set(1, a_y);

    return result;
}

void SaveCSV(double x[], double y[], int count, string filename, string x_head, string y_head){
    filename += ".csv";
    ofstream csv(filename);
    csv << setprecision(16);
    csv << x_head << ", " << y_head << "\n";
    for(int i = 0; i < count; i++){
        csv << x[i] << ", " << y[i] << "\n";
    }
}




void Backspace(int n){
    for(int i = 1; i >= n; i++){
        cout << "\b";
    }
}

vector<double> stun = {0, 0};
Planet sun(stun, stun, SUN_MASS, "Sun");






void RunOrbits(double years, void(*OrbitalPath)(double, int, Planet, bool, bool), bool plot, bool save){
    plot = 0;
    save = 1;
    years = 10;

    printf("Time Step: 30 days\n");
    OrbitalPath(years, 30, earth, plot, save);

    printf("Time Step: 7 days\n");
    OrbitalPath(years, 7, earth, plot, save);

    printf("Time Step: 1 day\n");
    OrbitalPath(years, 1, earth, plot, save);
}