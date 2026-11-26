#include "header.cxx"
using namespace std;

vector<double> RK4(vector<double> pos, vector<double> vel, double h, double (*dxdt)(vector<double>), double(*dydt)(vector<double>)){
    double yk1, yk2, yk3, yk4;
    double xk1, xk2, xk3, xk4;
    vector<double> position = pos;

    double h2 = h

    xk1 = dxdt(position);
    yk1 = dydt(position);

    position[0] = pos[0] + (xk1 * h2 / 2);
    position[1] = pos[1] + (yk1 * h2 / 2);

    xk2 = dxdt(position);
    yk2 = dydt(position);

    position[0] = pos[0] + (xk2 * h2 / 2);
    position[1] = pos[1] + (yk2 * h2 / 2);

    xk3 = dxdt(position);
    yk3 = dydt(position);

    position[0] = pos[0] + (xk3 * h2);
    position[1] = pos[1] + (yk3 * h2);

    xk3 = dxdt(position);
    yk3 = dydt(position);

    vel[0] += ((h/6.) * (xk1 + 2*xk2 + 2*xk3 + xk4));
    vel[1] += ((h/6.) * (yk1 + 2*yk2 + 2*yk3 + yk4));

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
        vel = RK4(pos, vel, step, x_acc, y_acc);

        pos[0] += (vel[0] * step);
        pos[1] += (vel[1] * step);

        printf("(%g, %g)\n", pos[0], pos[1]);

        x_path[i] = pos[0];
        y_path[i] = pos[1];

        angmom[i] = Mag(pos) *  EARTH_MASS * Mag(vel);
        energy[i] = (-MU_ES / Mag(pos)) + (.5 * EARTH_MASS * pow(Mag(vel), 2));
        time[i] = step * i;
    }
    
    gnuplot_one_function("orbit", "linespoints", "x", "y", x_path, y_path, count+1);
    //gnuplot_one_function("Angular Momentum over Time", "linespoints", "Time (s)", "Angular Momentum (J s)", time, angmom, count+1);
    //gnuplot_one_function("Energy Over Time", "linespoints", "Time (s)", "Energy (J)", time, energy, count+1);
}

int main(){
    printf("Euler Approximation of one year of Earth's orbit around the Sun (0,0)\n");
    /*printf("Time Step: 30 days\n");
    OrbitalPath(1, 30, init_pos, init_vel);
    printf("Time Step: 7 days\n");
    OrbitalPath(1, 7, init_pos, init_vel);*/
    printf("Time Step: 1 day\n");
    OrbitalPath(1, 7, init_pos, init_vel);

}