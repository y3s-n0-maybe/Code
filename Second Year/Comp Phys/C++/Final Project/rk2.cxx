#include "header.cxx"
using namespace std;

vector<double> RK2(vector<double> pos, vector<double> vel, double h, double (*dxdt)(vector<double>), double(*dydt)(vector<double>), double a2){// Using Heun's method
    double a1, a3, h2, yk1, yk2, xk1, xk2;

    a1 = 1 - a2;
    a3 = 1/(2*a2);

    h2 = a3*h;

    yk1 = a1 * dydt(pos);
    xk1 = a1 * dxdt(pos);
    
    pos[0] += xk1*h2 * h;
    pos[1] += yk1*h2 * h;
    
    yk2 = a2 * dydt(pos);
    xk2 = a2 * dxdt(pos);

    vel[0] += (h * (xk1 + xk2));
    vel[1] += (h * (yk1 + yk2));

    return vel;
}

void OrbitalPath(double years, int interval, vector<double> pos, vector<double> vel){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double x_path[count+1];
    double y_path[count+1];
    double angmom[count+1];
    double energy[count+1];
    double time[count+1];

    x_path[0] = pos[0];
    y_path[0] = pos[1];
    angmom[0] = Mag(pos) *  EARTH_MASS * Mag(vel); // vel & pos are (should be) perpendicular, sin theta = 1 & dissapears
    energy[0] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
    time[0] = 0;

    for (int i = 1; i <= count; i++){
        vel = RK2(pos, vel, step, x_acc, y_acc, 1);

        pos[0] += (vel[0] * step);
        pos[1] += (vel[1] * step);

        x_path[i] = pos[0];
        y_path[i] = pos[1];

        angmom[i] = Mag(pos) *  EARTH_MASS * Mag(vel);
        energy[i] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
        time[i] = step * i;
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
    OrbitalPath(10, 7, init_pos, init_vel);

}