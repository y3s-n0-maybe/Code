#include "0header.cxx"
using namespace std;

vector<double> RK4(vector<double> pos, vector<double> vel, double h, double (*dxdt)(vector<double>), double(*dydt)(vector<double>)){
    double ayk1, ayk2, ayk3, ayk4;
    double axk1, axk2, axk3, axk4;

    vector<double> position = pos;

    axk1 = dxdt(position);
    ayk1 = dydt(position);

    position[0] = pos[0] + (axk1 * h / 2);
    position[1] = pos[1] + (ayk1 * h / 2);

    axk2 = dxdt(position);
    ayk2 = dydt(position);

    position[0] = pos[0] + (axk2 * h / 2);
    position[1] = pos[1] + (ayk2 * h / 2);

    axk3 = dxdt(position);
    ayk3 = dydt(position);

    position[0] = pos[0] + (axk3 * h);
    position[1] = pos[1] + (ayk3 * h);

    axk4 = dxdt(position);
    ayk4 = dydt(position);

    vel[0] += ((h/6.) * (axk1 + 2*axk2 + 2*axk3 + axk4));
    vel[1] += ((h/6.) * (ayk1 + 2*ayk2 + 2*ayk3 + ayk4));

    return vel;
}


void OrbitalPath(double years, int interval, vector<double> pos, vector<double> vel){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double x[count+1];
    double y[count+1];
    double ang_mom[count+1];
    double energy[count+1];
    double time[count+1];

    x[0] = pos[0];
    y[0] = pos[1];
    ang_mom[0] = Mag(pos) *  EARTH_MASS * Mag(vel); // vel & pos are (should be) perpendicular, sin theta = 1 & dissapears
    energy[0] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
    time[0] = 0;

    for (int i = 1; i <= count; i++){
        vel = RK4(pos, vel, step, x_acc, y_acc);

        pos[0] += (vel[0] * step);
        pos[1] += (vel[1] * step);

        x[i] = pos[0];
        y[i] = pos[1];

        ang_mom[i] = Mag(pos) *  EARTH_MASS * Mag(vel);
        energy[i] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
        time[i] = step * i;
    }
    
    /*
    gnuplot_one_function("orbit", "linespoints", "x", "y", x, y, count+1);
    gnuplot_one_function("Angular Momentum over Time", "linespoints", "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
    gnuplot_one_function("Energy Over Time", "linespoints", "Time (s)", "Energy (J)", time, energy, count+1);
    */

    string filename = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/RK4/RK4_Step_" + to_string(interval);
    SaveCSV(x, y, count+1, filename + "_Orbit","Orbital Path (x)", "Orbital Path");
    SaveCSV(time, ang_mom, count+1, filename + "_Ang_Mom", "Time (s)", "Angular Momentum (J s)");
    SaveCSV(time, energy, count+1, filename + "_Energy", "Time (s)", "Energy (J)");
}

int main(){
    RunOrbits("RK4", OrbitalPath);
}