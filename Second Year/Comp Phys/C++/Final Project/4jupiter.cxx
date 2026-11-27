#include "0header.cxx"
using namespace std;

double jeta = theta + M_PI; // earth's angle + 180 degrees
vector<double> jinit_pos = {cos(jeta) * JU, sin(jeta) * JU}; // starting position
double jv = sqrt(GRAV * SUN_MASS / Mag(jinit_pos)); // jup's speed
vector<double> jinit_vel = {-sin(jeta) * jv, cos(jeta) * jv}; // initial velocity & position vectors

double jax(vector<double> obj_vec, vector<double> other_vec, double mass){
    // acceleration in the x direction given the objects position vector, the other objects position vector, and the objects mass
    vector<double> ej_vec{obj_vec[0] - other_vec[0], obj_vec[1] - other_vec[1]}; // vector between the two objects

    double je = (GRAV * JUPITER_MASS * EARTH_MASS) / (mass * pow(Mag(ej_vec), 2)) * cos(vectan2(ej_vec)); // force attracting the two
    double sun = -(GRAV * SUN_MASS / pow(Mag(obj_vec), 2)) * sin(vectan2(obj_vec)); // force attractin the object to the sun
    return je + sun; // total force
}

double jay(vector<double> obj_vec, vector<double> other_vec, double mass){
    // same as above but for the y direction
    vector<double> ej_vec{obj_vec[0] - other_vec[0], obj_vec[1] - other_vec[1]};

    double je = (GRAV * JUPITER_MASS * EARTH_MASS) / (mass * pow(Mag(ej_vec), 2)) * sin(vectan2(ej_vec));
    double sun = -(GRAV * SUN_MASS / pow(Mag(obj_vec), 2)) * cos(vectan2(obj_vec));
    return je + sun;
}

vector<double> RK4(vector<double> pos, vector<double> vel, vector<double> obj_pos, double h, double (*dxdt)(vector<double>, vector<double>, double), double(*dydt)(vector<double>, vector<double>, double), double mass){
    double ayk1, ayk2, ayk3, ayk4;
    double axk1, axk2, axk3, axk4;

    vector<double> position = pos;

    axk1 = dxdt(position, obj_pos, mass);
    ayk1 = dydt(position, obj_pos, mass);

    position[0] = pos[0] + (axk1 * h / 2);
    position[1] = pos[1] + (ayk1 * h / 2);

    axk2 = dxdt(position, obj_pos, mass);
    ayk2 = dydt(position, obj_pos, mass);

    position[0] = pos[0] + (axk2 * h / 2);
    position[1] = pos[1] + (ayk2 * h / 2);

    axk3 = dxdt(position, obj_pos, mass);
    ayk3 = dydt(position, obj_pos, mass);

    position[0] = pos[0] + (axk3 * h);
    position[1] = pos[1] + (ayk3 * h);

    axk4 = dxdt(position, obj_pos, mass);
    ayk4 = dydt(position, obj_pos, mass);

    vel[0] += ((h/6.) * (axk1 + 2*axk2 + 2*axk3 + axk4));
    vel[1] += ((h/6.) * (ayk1 + 2*ayk2 + 2*ayk3 + ayk4));

    return vel;
}

void OrbitalPath(double years, int interval, vector<double> e_pos, vector<double> e_vel, vector<double> j_pos, vector<double> j_vel, string style){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double ex[count+1];
    double ey[count+1];

    double jx[count+1];
    double jy[count+1];

    double ang_mom[count+1];
    double energy[count+1];

    double jam[count+1];
    double jenergy[count+1];

    double time[count+1];

    for (int i = 0; i <= count; i++){
        // record values first such that the initial values are preserved
        ex[i] = e_pos[0];
        ey[i] = e_pos[1];

        jx[i] = j_pos[0];
        jy[i] = j_pos[1];

        ang_mom[i] = Mag(e_pos) *  EARTH_MASS * Mag(e_vel);
        energy[i] = (-MU_ES / Mag(e_pos)) + (.5 * EARTH_MASS * pow(Mag(e_vel), 2));

        jam[i] = Mag(j_pos) *  JUPITER_MASS * Mag(j_vel); 
        jenergy[i] = (-MU_JS / Mag(j_pos)) + (.5 * JUPITER_MASS * pow(Mag(j_vel), 2));

        time[i] = step * i;

        // update values so they're correct for the next cycle
        e_vel = RK4(e_pos, e_vel, j_pos, step, jax, jay, EARTH_MASS);
        j_vel = RK4(j_pos, j_vel, e_pos, step, jax, jay, JUPITER_MASS);

        e_pos[0] += (e_vel[0] * step);
        e_pos[1] += (e_vel[1] * step);

        j_pos[0] += (j_vel[0] * step);
        j_pos[1] += (j_vel[1] * step);
    }

    /*
    gnuplot_two_functions("orbit", style, "x", "y", ex, ey, count+1, "Earth's Orbit", jx, jy, count+1, "Jupiter's Orbit");

    gnuplot_one_function("Earth's Angular Momentum over Time", style, "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
    gnuplot_one_function("Earth's Energy Over Time", style, "Time (s)", "Energy (J)", time, energy, count+1);

    gnuplot_one_function("Jupiter's Angular Momentum over Time", style, "Time (s)", "Angular Momentum (J s)", time, jam, count+1);
    gnuplot_one_function("Jupiter's Energy Over Time", style, "Time (s)", "Energy (J)", time, jenergy, count+1);
    */
    
    string filename = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/Jupiter/Orbit_Step_" + to_string(interval);
    SaveCSV2d(ex, ey, jx, jy, count+1, filename, "Orbital Path (x)", "Orbital Path (Earth)", "X", "Orbital Path (Jupiter)");

    filename = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/Jupiter/Earth_Step_" + to_string(interval) + "_";
    SaveCSV(time, ang_mom, count+1, filename + "Ang_Mom", "Time (s)", "Angular Momentum (J s)");
    SaveCSV(time, energy, count+1, filename + "Energy", "Time (s)", "Energy (J)");

    filename = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/Jupiter/Jupiter_Step_" + to_string(interval) + "_";
    SaveCSV(time, jam, count+1, filename + "Ang_Mom", "Time (s)", "Angular Momentum (J s)");
    SaveCSV(time, jenergy, count+1, filename + "Energy", "Time (s)", "Energy (J)");

}

int main(){
    printf("RK4 approximation of 12 years (~1 Jovian year) of Jupiter's orbit around the Sun (0,0), Earth included.\n");

    printf("Time Step: 30 days\n");
    OrbitalPath(12, 30, init_pos, init_vel, jinit_pos, jinit_vel, "lines");

    printf("Time Step: 7 days\n");
    OrbitalPath(12, 7, init_pos, init_vel, jinit_pos, jinit_vel, "lines");

    printf("Time Step: 1 day\n");
    OrbitalPath(12, 1, init_pos, init_vel, jinit_pos, jinit_vel, "lines");
}