#include "header.cxx"
using namespace std;

double jeta = theta + M_PI;
vector<double> jinit_pos = {cos(jeta) * JU, sin(jeta) * JU};
double jv = sqrt(GRAV * SUN_MASS / Mag(jinit_pos)); // jup's speed
vector<double> jinit_vel = {-sin(jeta) * jv, cos(jeta) * jv}; // initial velocity & position vectors

double jax(vector<double> obj_vec, vector<double> other_vec, double mass){
    vector<double> ej_vec{obj_vec[0] - other_vec[0], obj_vec[1] - other_vec[1]};

    double je = (GRAV * JUPITER_MASS * EARTH_MASS) / (mass * pow(Mag(ej_vec), 2)) * cos(vectan2(ej_vec));
    double sun = -(GRAV * SUN_MASS / pow(Mag(obj_vec), 2)) * sin(vectan2(obj_vec));
    return je + sun;
}

double jay(vector<double> obj_vec, vector<double> other_vec, double mass){
    vector<double> ej_vec{obj_vec[0] - other_vec[0], obj_vec[1] - other_vec[1]};

    double je = (GRAV * JUPITER_MASS * EARTH_MASS) / (mass * pow(Mag(ej_vec), 2)) * sin(vectan2(ej_vec));
    double sun = -(GRAV * SUN_MASS / pow(Mag(obj_vec), 2)) * cos(vectan2(obj_vec));
    return je + sun;
}

void OrbitalPath(double years, int interval, vector<double> e_pos, vector<double> e_vel, vector<double> j_pos, vector<double> j_vel){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double ex[count+1];
    double ey[count+1];

    double jx[count+1];
    double jy[count+1];

    double angmom[count+1];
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

        angmom[i] = Mag(e_pos) *  EARTH_MASS * Mag(e_vel);
        energy[i] = (-MU_ES / Mag(e_pos)) + (.5 * EARTH_MASS * pow(Mag(e_vel), 2));

        jam[i] = Mag(j_pos) *  JUPITER_MASS * Mag(j_vel); 
        jenergy[i] = (-MU_JS / Mag(j_pos)) + (.5 * JUPITER_MASS * pow(Mag(j_vel), 2));

        time[i] = step * i;

        // update values so they're correct for the next cycle
        e_vel[0] += jax(e_pos, j_pos, EARTH_MASS) * step;
        e_vel[1] += jay(e_pos, j_pos, EARTH_MASS) * step;

        j_vel[0] += jax(j_pos, e_pos, JUPITER_MASS) * step;
        j_vel[1] += jay(j_pos, e_pos, JUPITER_MASS) * step;

        e_pos[0] += (e_vel[0] * step);
        e_pos[1] += (e_vel[1] * step);

        j_pos[0] += (j_vel[0] * step);
        j_pos[1] += (j_vel[1] * step);
    }

    gnuplot_two_functions("orbit", "linespoints", "x", "y", ex, ey, count+1, "Earth's Orbit", jx, jy, count+1, "Jupiter's Orbit");

    gnuplot_one_function("Earth's Angular Momentum over Time", "linespoints", "Time (s)", "Angular Momentum (J s)", time, angmom, count+1);
    gnuplot_one_function("Earth's Energy Over Time", "linespoints", "Time (s)", "Energy (J)", time, energy, count+1);

    gnuplot_one_function("Jupiter's Angular Momentum over Time", "linespoints", "Time (s)", "Angular Momentum (J s)", time, jam, count+1);
    gnuplot_one_function("Jupiter's Energy Over Time", "linespoints", "Time (s)", "Energy (J)", time, jenergy, count+1);
}

int main(){
    printf("Euler Approximation of one year of Earth's orbit around the Sun (0,0)\n");
    /*printf("Time Step: 30 days\n");
    OrbitalPath(1, 30, init_pos, init_vel);
    printf("Time Step: 7 days\n");
    OrbitalPath(1, 7, init_pos, init_vel);
    printf("Time Step: 1 day\n");*/
    OrbitalPath(20, 14, init_pos, init_vel, jinit_pos, jinit_vel);
}