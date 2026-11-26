#include "header.cxx"
using namespace std;

void OrbitalPath(double years, int interval, vector<double> pos, vector<double> vel){

    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double x_path[count+1];
    double y_path[count+1];
    double angmom[count+1];
    double energy[count+1];
    double time[count+1];

    for (int i = 0; i <= count; i++){
        printf("%g, %g\n", pos[0], pos[1]);

        angmom[i] = Mag(pos) *  EARTH_MASS * Mag(vel);
        energy[i] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
        time[i] = step * i;

        x_path[i] = pos[0];
        y_path[i] = pos[1];

        vel[0] += x_acc(pos) * step;
        vel[1] += y_acc(pos) * step;

        pos[0] += (vel[0] * step);
        pos[1] += (vel[1] * step);
    }

    gnuplot_one_function("orbit", "linespoints", "x", "y", x_path, y_path, count+1);
    gnuplot_one_function("Angular Momentum over Time", "linespoints", "Time (s)", "Angular Momentum (J s)", time, angmom, count+1);
    gnuplot_one_function("Energy Over Time", "linespoints", "Time (s)", "Energy (J)", time, energy, count+1);
}

int main(){
    printf("Euler Approximation of one year of Earth's orbit around the Sun (0,0)\n");
    /*printf("Time Step: 30 days\n");
    OrbitalPath(1, 30, init_pos, init_vel);
    printf("Time Step: 7 days\n");
    OrbitalPath(1, 7, init_pos, init_vel);
    printf("Time Step: 1 day\n");*/
    OrbitalPath(1, 7, init_pos, init_vel);
}