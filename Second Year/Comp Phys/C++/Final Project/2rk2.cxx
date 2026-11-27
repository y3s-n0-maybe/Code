#include "0header.cxx"
using namespace std;

vector<double> RK2(vector<double> pos, vector<double> vel, double h, double (*dxdt)(vector<double>), double(*dydt)(vector<double>), double a2){// Using Heun's method
    double a1, a3, h2, yk1, yk2, xk1, xk2;

    a1 = 1 - a2;
    a3 = 1/(2*a2);

    h2 = a3*h;

    xk1 = a1 * dxdt(pos);
    yk1 = a1 * dydt(pos);
    
    pos[0] += xk1*h2;
    pos[1] += yk1*h2;
  
    xk2 = a2 * dxdt(pos);
    yk2 = a2 * dydt(pos);

    vel[0] += (h * (xk1 + xk2));
    vel[1] += (h * (yk1 + yk2));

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
        vel = RK2(pos, vel, step, x_acc, y_acc, 1);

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

    // saving data
    string filename = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/RK2/RK2_Step_" + to_string(interval);
    SaveCSV(x, y, count+1, filename + "_Orbit", "Orbital Path (x)", "Orbital Path");
    SaveCSV(time, ang_mom, count+1, filename + "_Ang_Mom", "Time (s)", "Angular Momentum (J s)");
    SaveCSV(time, energy, count+1, filename + "_Energy", "Time (s)", "Energy (J)");
}

int main(){
    RunOrbits("RK2", OrbitalPath);
}