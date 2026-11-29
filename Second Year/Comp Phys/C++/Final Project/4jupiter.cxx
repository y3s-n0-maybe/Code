#include "0header.cxx"
using namespace std;

const int planets = 1;
Planet solsys[planets] = {jupiter}; // mercury, venus, earth, mars, jupiter, saturn; 

void SaveCSV2d(double x[][planets], double y[][planets], int np, int count, string filename, string planet_names[planets]){
    filename += ".csv";
    ofstream csv(filename);
    csv << setprecision(16);
    for(int i = 0; i < np; i++){
        csv << planet_names[i] << " X" << ", " << planet_names[i] << " Y" << ", ";
    }
    csv << "\n";
    for(int i = 0; i < count; i++){
        for(int n = 0; n < np; n++){
            csv << x[i][n] << ", " << y[i][n] << ", ";
        }
        csv << "\n";
    }
}

MathVec jac(int index, Planet arr[]){
    Planet plan = arr[index];
    double force, forcex, forcey = 0;
    double sun, sunx, suny = 0;
    MathVec s;
    MathVec result(2);

    for(int i = 0; i < planets; i++){
        if(i != index){
            s = arr[i].pos - plan.pos;
            force = -(GRAV * arr[i].mass)/(pow(s.Mag(), 2));
            forcex += force * cos(s.Angle());
            forcey += force * sin(s.Angle());
        }
    }

    sun = -(GRAV * SUN_MASS / pow(plan.Radius(), 2));
    sunx = sun * sin(plan.Anomaly());
    suny = sun * cos(plan.Anomaly());

    result.Set(0, forcex + sunx);
    result.Set(1, forcey + suny);
    return result;
}

Planet RK4(int index, double h, Planet arr[]){
    MathVec ak1, ak2, ak3, ak4;
    MathVec vk1, vk2, vk3, vk4;

    Planet q = arr[index];

    ak1 = jac(index, arr);
    vk1 = arr[index].vel;

    arr[index].vel = q.vel + ak1 * .5 * h;  
    arr[index].pos = q.pos + vk1 * .5 * h;

    ak2 = jac(index, arr);
    vk2 = arr[index].vel;

    arr[index].vel = q.vel + ak2 * .5 * h;  
    arr[index].pos = q.pos + vk2 * .5 * h;

    ak3 = jac(index, arr);
    vk3 = arr[index].vel;

    arr[index].vel = q.vel + ak3 * h;  
    arr[index].pos = q.pos + vk3 * h;

    ak4 = jac(index, arr);
    vk4 = arr[index].vel;

    q.vel += (ak1 + ak2 * 2 + ak3 * 2 + ak4) * (h/6);
    q.pos += (vk1 + vk2 * 2 + vk3 * 2 + vk4) * (h/6);

    return q;
}

void OrbitalPath(double years, int interval, Planet arr[], bool plot, bool save){
    int count = 365/interval * years;
    double step = years * YEAR / count;
    
    double x[count+1][planets];
    double y[count+1][planets];

    double angmom[planets][count+1];
    double energy[planets][count+1];

    double time[count+1];

    for (int i = 0; i <= count; i++){
        time[i] = step * i;
        for (int n = 0; n < planets; n++){
            x[i][n] = arr[n].X();
            y[i][n] = arr[n].Y();

            angmom[n][i] = arr[n].AngularMomentum();
            energy[n][i] = arr[n].Energy();

            arr[n] = RK4(n, step, arr);
        }
    }

    if(plot == true){
        //gnuplot_two_functions("orbit", "lines", "x", "y", x[0], y[0], count+1, "Earth's Orbit", x[1], y[1], count+1, "Jupiter's Orbit");

        //gnuplot_one_function("Earth's Angular Momentum over Time", "lines", "Time (s)", "Angular Momentum (J s)", time, ang_mom, count+1);
        //gnuplot_one_function("Earth's Energy Over Time", "lines", "Time (s)", "Energy (J)", time, energy, count+1);

        //gnuplot_one_function("Jupiter's Angular Momentum over Time", "lines", "Time (s)", "Angular Momentum (J s)", time, jam, count+1);
        //gnuplot_one_function("Jupiter's Energy Over Time", "lines", "Time (s)", "Energy (J)", time, jenergy, count+1);
    }
    
    if(save == true){
        string names[planets];
        for(int i = 0; i < planets; i++){
            names[i] = arr[i].name;
        }
        string dir = data_dir + "Jupiter/";
        string filename = dir + "Orbit_Step_" + to_string(interval);
        SaveCSV2d(x, y, planets, count+1, filename, names);
        /*
        for(int i = 0; i < planets; i++){
            filename = dir + arr[i].name + "_Step_" + to_string(interval) + "_";
            SaveCSV(time, angmom[i], count+1, filename + "Ang_Mom", "Time (s)", "Angular Momentum (J s)");
            SaveCSV(time, energy[i], count+1, filename + "Energy", "Time (s)", "Energy (J)");
        }
        */
    }
}

void RunJOrbits(bool plot, bool save, double years){
    printf("RK4 approximation of 50 years of Jupiter's orbit around the Sun (0,0), Earth included.\n");
    
    printf("Time Step: 30 days\n");
    Planet ss[planets] = solsys;
    OrbitalPath(years, 30, ss, plot, save);

    Planet sos[planets] = solsys;
    printf("Time Step: 7 days\n");
    OrbitalPath(years, 7, sos, plot, save);

    Planet soos[planets] = solsys;
    printf("Time Step: 1 day\n");
    OrbitalPath(years, 1, soos, plot, save);
}

int main(){
    RunJOrbits(1, 1, 10);
}