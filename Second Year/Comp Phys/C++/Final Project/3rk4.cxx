#include "0header.cxx"
using namespace std;

Planet RK4(Planet plan, double h){
    MathVec ak1, ak2, ak3, ak4;
    MathVec vk1, vk2, vk3, vk4;
    Planet q = plan;

    ak1 = Acceleration(plan);
    vk1 = plan.vel;

    q.vel = plan.vel + ak1 * .5 * h;  
    q.pos = plan.pos + vk1 * .5 * h;

    ak2 = Acceleration(q);
    vk2 = q.vel;

    q.vel = plan.vel + ak2 * .5 * h;  
    q.pos = plan.pos + vk2 * .5 * h;

    ak3 = Acceleration(q);
    vk3 = q.vel;

    q.vel = plan.vel + ak3 * h;  
    q.pos = plan.pos + vk3 * h;

    ak4 = Acceleration(q);
    vk4 = q.vel;

    plan.vel += (ak1 + ak2 * 2 + ak3 * 2 + ak4) * (h/6);
    plan.pos += (vk1 + vk2 * 2 + vk3 * 2 + vk4) * (h/6);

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

        plan = RK4(plan, step);
    }

    // plotting
    if(plot == true){
        gnuplot_one_function("orbit", "lines", "x", "y", x, y, count+1);
        gnuplot_one_function("Angular Momentum over Time", "lines", "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
        gnuplot_one_function("Energy Over Time", "lines", "Time (s)", "Energy (J)", time, energy, count+1);
    }

    // saving data
    if(save == true){
        string filename = data_dir + "RK4/RK4_Step_" + to_string(interval);
        SaveCSV(x, y, count+1, filename + "_Orbit", "Orbital Path (x)", "Orbital Path");
        SaveCSV(time, ang_mom, count+1, filename + "_Ang_Mom", "Time (s)", "Angular Momentum (J s)");
        SaveCSV(time, energy, count+1, filename + "_Energy", "Time (s)", "Energy (J)");
    }
}

int main(){
    RunOrbits(5, OrbitalPath, 1, 0);
}