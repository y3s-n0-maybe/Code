#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <tuple>
#include <fstream>
#include <iomanip>
#include "gnuplot.cxx"
using namespace std;

// Magnitude of a given vector
double Mag(vector<double> vec){
    double sum = 0;
    for(double item : vec){
        sum += item*item;
    }
    return sqrt(sum);
}

// angle of a vector from the x axis
double vectan2(vector<double> vec){
    return atan2(vec[0], vec[1]);
}

const double GRAV = 6.6743015 * pow(10, -11); // m^3 kg^-1 s^-1, gravitational constant
const double EARTH_MASS = 5.9722 * pow(10, 24); // kg, mass of earth
const double SUN_MASS = 1.988416 * pow(10, 30); // kg, mass of sun
const double JUPITER_MASS = 1.89813 * pow(10, 27); // kg, mass of jupiter
const double AU =  1.495978707 * pow(10, 11); // m, average distance from earth to sun
const double JU = 7.78479 * pow(10,11); //m, average distance from jup to sun, styled in the form of AU
const double YEAR = 31556926;  // s, a year in seconds 
const double MU_ES = GRAV * (EARTH_MASS + SUN_MASS); // standard gravitational parameter of the earth-sun system
const double MU_JS = GRAV * (JUPITER_MASS + SUN_MASS); // sgp of the jup-sun system

double theta = M_PI_4; // the starting angle of earth, 45 degrees

vector<double> init_pos = {cos(theta) * AU, sin(theta) * AU}; // initial position of earth
double v = sqrt(GRAV * SUN_MASS / Mag(init_pos)); // earth's speed
vector<double> init_vel = {-sin(theta) * v, cos(theta) * v}; // initial velocity & position vectors

double x_acc(vector<double> vec){ // acceleration in the x direction given a position vector
    double a_x = -(GRAV * SUN_MASS / pow(Mag(vec), 2)) * sin(vectan2(vec));
    return a_x;
}

double y_acc(vector<double> vec){ // acceleration in the y direction given a position vector
    double a_y = -(GRAV * SUN_MASS / pow(Mag(vec), 2)) * cos(vectan2(vec));
    return a_y;
}

void SaveCSV(double x[], double y[], int count, string filename, string x_head, string y_head){
    ofstream csv(filename);
    csv << setprecision(16);
    csv << x_head << ", " << y_head << "\n";
    for(int i = 0; i < count; i++){
        csv << x[i] << ", " << y[i] << "\n";
    }
}

void SaveCSV2d(double x1[], double y1[], double x2[], double y2[], int count, string filename, string x1_head, string y1_head, string x2_head, string y2_head){
    ofstream csv(filename);
    csv << setprecision(16);
    csv << x1_head << ", " << y1_head << ", " << x2_head << ", " << y2_head << "\n";
    for(int i = 0; i < count; i++){
        csv << x1[i] << ", " << y1[i] << ", " << x2[i] << ", " << y2[i] <<"\n";
    }
}

void RunOrbits(string type, void(*OrbitalPath)(double, int, vector<double>, vector<double>)){
    cout << type;
    printf(" Approximation of 5 years of Earth's orbit around the Sun (0,0)\n", type);

    printf("Time Step: 30 days\n");
    OrbitalPath(5, 30, init_pos, init_vel);

    printf("Time Step: 7 days\n");
    OrbitalPath(5, 7, init_pos, init_vel);

    printf("Time Step: 1 day\n");
    OrbitalPath(5, 1, init_pos, init_vel);
}