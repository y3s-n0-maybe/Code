#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <math.h>
using namespace std;

const double gee = -9.8;
const double v_z = 5;

double EulerApprox(double y_zero, double dydx, double h, double x){
    double steps = x/h;
    double y = y_zero;
    for(int i = 0; i < steps; i++){
        y += dydx * h;
    }
    return y;
}

int main(){
    double arr[3] = {2, .5, .1};
    printf("Steps: \tApprox: \n");
    for(double i : arr){
        double eay = EulerApprox(5, gee, i, 2);
        printf("%g \t%g \n", i, eay);
    }
}