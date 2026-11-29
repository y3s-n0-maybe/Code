#include "0header.cxx"
using namespace std;

void OrbitalPath(double years, int interval, Planet plan, bool plot, bool save){
    int count = 365/interval * years; // amount of iterations
    double step = years * YEAR / count; // time step in seconds
    
    // arrays to store all necessary data for plotting
    double x[count+1];
    double y[count+1]; 
    double ang_mom[count+1];
    double energy[count+1];
    double time[count+1];

    for (int i = 0; i <= count; i++){
        // recording values
        ang_mom[i] = plan.AngularMomentum(); // position & velocity are (should be) perpendicular, so no sin(theta) needed
        energy[i] = plan.Energy(); // potential - kinetic energy
        time[i] = step * i;

        x[i] = plan.X();
        y[i] = plan.Y();

        // evolving values for next iteration
        // done this way as to not need to set initial values
        plan.vel += (Acceleration(plan) * step);
        plan.pos += (plan.vel * step);
    }

    // plotting
    if(plot == true){
        gnuplot_one_function("orbit", "lines", "x", "y", x, y, count+1);
        gnuplot_one_function("Angular Momentum over Time", "lines", "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
        gnuplot_one_function("Energy Over Time", "lines", "Time (s)", "Energy (J)", time, energy, count+1);
    }

    // saving data
    if(save == true){
        string filename = data_dir + "Euler/Euler_Step_" + to_string(interval);
        SaveCSV(x, y, count+1, filename + "_Orbit", "Orbital Path (x)", "Orbital Path");
        SaveCSV(time, ang_mom, count+1, filename + "_Ang_Mom", "Time (s)", "Angular Momentum (J s)");
        SaveCSV(time, energy, count+1, filename + "_Energy", "Time (s)", "Energy (J)");
    }
}

int main(){
    RunOrbits(5, OrbitalPath, true, false);
}