#include "header.cxx"
using namespace std;

double dy(double x, double y){
    return sin(x) * sin(x) * y;
}

double fx(double x){
    double y = exp(.5 * (x - sin(x)*cos(x)));
    return y;
}

void testRK4print(){
    for (int i = 1; i < 21; i++){
        double y = RK4(0, 1, i, dy, 100);
        printf("Delta: %d, Result: %g, Error: %g%%\n", i, y, PercentageError(y, fx(i)));
    }
}

void testRK2print(){
    double rk2[3], errors[3];
    for (int i = 1; i < 21; i++){
        for(int j = 0; j < 3; j++){
            rk2[j] = RK2(0, 1, i, dy, 1000, j+1);
            errors[j] = PercentageError(rk2[j], fx(i));
        }
        
        printf("%d: H: %g, E: %g%%, M: %g, E: %g%%, R: %g, E: %g%%\n", i, rk2[0], errors[0], rk2[1], errors[1], rk2[2], errors[2]);
    }
}

void testEulerprint(){
    for (int i = 1; i < 21; i++){
        double y = Euler(0, 1, i, dy, 1000);
        printf("Delta: %d, Result: %g, Error: %g%%\n", i, y, PercentageError(y, fx(i)));
    }
}

void testfuncprint(double (*f)(double, double)){
    for (int i = 1; i < 21; i++)
    {
        for (int j = 1; j < 21; j++)
        {
            printf("i: %d, j %d, %g \n", i, j, f(i, j));
        }
        printf("\n");
    }
}



int main(){
    testRK2print();

        double ay_k1, ay_k2, ay_k3, ay_k4;
    double ax_k1, ax_k2, ax_k3, ax_k4;

    double vy_k1, vy_k2, vy_k3, vy_k4;
    double vx_k1, vx_k2, vx_k3, vx_k4;

    vector<double> position = pos;
    vector<double> velocity = vel;
    vector<double> result(4);

    ax_k1 = dvx_dt(position);
    ay_k1 = dvy_dt(position);

    vx_k1 = vel[0] + ax_k1 * h / 2;
    vy_k1 = vel[1] + ax_k1 * h / 2;

    position[0] = pos[0] + vx_k1 * h / 2;
    position[1] = pos[1] + vy_k1 * h / 2;

    ax_k2 = dvx_dt(position);
    ay_k2 = dvy_dt(position);

    vx_k1 = vel[0] + ax_k2 * h / 2;
    vy_k1 = vel[1] + ax_k2 * h / 2;

    position[0] = pos[0] + vx_k2 * h / 2;
    position[1] = pos[1] + vy_k2 * h / 2;

    ax_k3 = dvx_dt(position);
    ay_k3 = dvy_dt(position);

    vx_k1 = vel[0] + ax_k3 * h;
    vy_k1 = vel[1] + ax_k3 * h;

    position[0] = pos[0] + vx_k2 * h;
    position[1] = pos[1] + vy_k2 * h;

    ax_k4 = dvx_dt(position);
    ay_k4 = dvy_dt(position);

    result[0] += ((h/6.) * (vx_k1 + 2*vx_k2 + 2*vx_k3 + vx_k4));
    result[1] += ((h/6.) * (vy_k1 + 2*vy_k2 + 2*vy_k3 + vy_k4));
    result[2] += ((h/6.) * (ax_k1 + 2*ax_k2 + 2*ax_k3 + ax_k4));
    result[3] += ((h/6.) * (ay_k1 + 2*ay_k2 + 2*ay_k3 + ay_k4));

    return result;
}