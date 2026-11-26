#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <tuple>
#include "gnuplot.cxx"
using namespace std;

double Mag(vector<double> vec){
    double sum = 0;
    for(double item : vec){
        sum += item*item;
    }
    return sqrt(sum);
}

double vectan2(vector<double> vec){
    return atan2(vec[0], vec[1]);
}

const double GRAV = 6.6743015 * pow(10, -11); // m^3 kg^-1 s^-1, gravitational constant
const double EARTH_MASS = 5.9722 * pow(10, 24); // kg, mass of earth
const double SUN_MASS = 1.988416 * pow(10, 30); // kg, mass of sun
const double JUPITER_MASS = 1.89813 * pow(10, 27); // kg, mass of jupiter
const double AU =  1.495978707 * pow(10, 11); // m, average distance from earth to sun
const double JU = 7.78479 * pow(10,11);
const double YEAR = 31556926;  // a year in seconds
const double MU_ES = GRAV * (EARTH_MASS + SUN_MASS); // standard gravitational paramterer of the earth-sun system
const double MU_JS = GRAV * (JUPITER_MASS + SUN_MASS);

double theta = M_PI_4; // the starting angle of earth, 45 degrees

vector<double> init_pos = {cos(theta) * AU, sin(theta) * AU};
double v = sqrt(GRAV * SUN_MASS / Mag(init_pos)); // earth's speed
vector<double> init_vel = {-sin(theta) * v, cos(theta) * v}; // initial velocity & position vectors

double x_acc(vector<double> vec){
    double a_x = -(GRAV * SUN_MASS / pow(Mag(vec), 2)) * sin(vectan2(vec));
    return a_x;
}

double y_acc(vector<double> vec){
    double a_y = -(GRAV * SUN_MASS / pow(Mag(vec), 2)) * cos(vectan2(vec));
    return a_y;
}