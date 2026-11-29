#include "math_vector.cxx"
using namespace std;

class Planet{
    public:
        MathVec pos;
        MathVec vel;
        double mass;
        string name;

        Planet(MathVec, MathVec, double, string);
        Planet(vector<double>, vector<double>, double, string);
        Planet(double, double, double, double, string);
        Planet(double, double, string);

        double X();
        double Y();
        double VX();
        double VY();

        double Anomaly();
        double Radius();
        double Speed();

        double Mu();
        double AngularMomentum();
        MathVec AngMomCrossProd();
        double Energy();
};

const double GRAV = 6.6743015 * pow(10, -11); // m^3 kg^-1 s^-1, gravitational constant
const double SUN_MASS = 1.988416 * pow(10, 30); // kg, mass of sun

Planet::Planet(MathVec position, MathVec velocity, double mass, string name){
    this->pos = position;
    this->vel = velocity;
    this->mass = mass;
    this->name = name;
}

Planet::Planet(double theta, double a, double mass, double e, string name){
    double b = a * sqrt(1 - pow(e, 2));

    vector<double> posit = {cos(theta) * a, sin(theta) * b};
    MathVec position(posit);

    double v = sqrt(GRAV * SUN_MASS / position.Mag());
    vector<double> veloc = {-sin(theta) * v, cos(theta) * v};
    MathVec velocity(veloc, 2);

    this->pos = position;
    this->vel = velocity;
    this->mass = mass;
    this->name = name;
}

Planet::Planet(double r, double mass, string name){
    vector<double> posit = {r, 0};
    MathVec position(posit);

    double v = sqrt(GRAV * SUN_MASS / position.Mag());
    vector<double> veloc = {0, v};
    MathVec velocity(veloc, 2);

    this->pos = position;
    this->vel = velocity;
    this->mass = mass;
    this->name = name;
}

Planet::Planet(vector<double> position, vector<double> velocity, double mass, string name){
    MathVec posit(position);
    MathVec veloc(velocity);

    this->pos = posit;
    this->vel = veloc;
    this->mass = mass;
    this->name = name;
}

double Planet::Radius(){
    return this->pos.Mag();
}

double Planet::Speed(){
    return this->vel.Mag();
}

double Planet::Mu(){
    return GRAV * (SUN_MASS + mass);
}

double Planet::Energy(){
    double pot = - (GRAV * mass * SUN_MASS) / (this->Radius());
    double kin = - 0.5 * mass * pow(this->Speed(), 2);
    return pot + kin;
}

MathVec Planet::AngMomCrossProd(){
    MathVec position = pos;
    MathVec momentum = vel * mass;

    position.Set(2, 0, true);
    momentum.Set(2, 0, true);

    return CrossProd3D(position, momentum);
}

double Planet::AngularMomentum(){
    return pos.Mag() * vel.Mag() * mass;
}

double Planet::X(){
    return this->pos(0);
}

double Planet::Y(){
    return this->pos(1);
}

double Planet::VX(){
    return this->vel(0);
}

double Planet::VY(){
    return this->vel(1);
}

double Planet::Anomaly(){
    return this->pos.Angle();
}

Planet mercury(pt(5.7909, 10), pt(3.3011, 23), "Mercury");
Planet venus  (pt(1.0821, 11), pt(4.8673, 24), "Venus");
Planet earth  (pt(1.4959, 11), pt(5.9722, 24), "Earth");
Planet mars   (pt(2.2794, 11), pt(6.4171, 23), "Mars");
Planet jupiter(pt(7.7848, 12), pt(1.8981, 27), "Jupiter");
Planet saturn (pt(1.4353, 12), pt(5.6832, 26), "Saturn");