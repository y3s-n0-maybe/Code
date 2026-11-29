#include "0header.cxx"
using namespace std;

Planet RK2(Planet plan, double h, double a2){// Using Heun's method
    double a1, a3, h1, h2;
    MathVec k1, k2;

    a1 = 1 - a2; //h: .5, r: .33, m: 0
    a3 = 1/(2*a2); //h: 1, r: .75 h, m: .5
    h1 = a1 * h; // h: .5h, r: .33h, m: 0h
    h2 = a2 * h; // h: .5h, r: .66h, m: 1h

    /*
    k1 = Acceleration(plan)
    k2 = Acceleration(plan + a3*k1)
    y = h*(a1*k1 + a2 * k2)*/

    plan.vel += (Acceleration(plan) * h1);
    plan.pos += (plan.vel * h1);
  
    plan.vel += (Acceleration(plan) * a3 * h2);
    plan.pos += (plan.vel * h2);

    return plan;
}

void OrbitalPath(double years, int interval, Planet plan, bool plot, bool save){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double x[count+1];
    double y[count+1];
    double ang_mom[count+1];
    double energy[count+1];
    double time[count+1];

    for (int i = 0; i <= count; i++){
        ang_mom[i] = plan.AngularMomentum();
        energy[i] = plan.Energy();
        time[i] = step * i;

        x[i] = plan.X();
        y[i] = plan.Y();

        plan = RK2(plan, step, 0.5);
    }

    // plotting
    if(plot == true){
        gnuplot_one_function("orbit", "lines", "x", "y", x, y, count+1);
        gnuplot_one_function("Angular Momentum over Time", "lines", "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
        gnuplot_one_function("Energy Over Time", "lines", "Time (s)", "Energy (J)", time, energy, count+1);
    }

    // saving data
    if(save == true){
        string filename = data_dir + "RK2/RK2_Step_" + to_string(interval);
        SaveCSV(x, y, count+1, filename + "_Orbit", "Orbital Path (x)", "Orbital Path");
        SaveCSV(time, ang_mom, count+1, filename + "_Ang_Mom", "Time (s)", "Angular Momentum (J s)");
        SaveCSV(time, energy, count+1, filename + "_Energy", "Time (s)", "Energy (J)");
    }
}

int main(){
    RunOrbits(5, OrbitalPath, true, false);
}