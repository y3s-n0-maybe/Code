#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <math.h>
using namespace std;

double Bisection(double (*f)(double), double x_lower, double x_upper, double tolerance, double max_iter){
    double x_mid = (x_lower + x_upper)/2;
    int n = 0;

    while(abs(f(x_mid)) > tolerance && n < max_iter){
        n++;

        if(f(x_lower) * f(x_upper) < 0){
            x_mid = (x_lower + x_upper)/2;
            double prod = f(x_mid) * f(x_upper);
            
            if(prod < 0){
                x_lower = x_mid;
            }
            else if (prod > 0){
                x_upper = x_mid;
            }
            else if(prod = 0){
                break;
            }
        }
        else{
            //cout << "Starting values do not bisect 0";
            break;
        }
    }

    return x_mid;
}

double IntegralApproximation(double a, double b, int n, double (*func)(double)){
    double h = (b - a) / n;
    double y = 0;

    for(double i = 0; i <= n; i++){
        y += h * ((func(a + (i * h)) + func(a + ((i+1) * h))) / 2 );
    }
    return y;
}

double fx(double x){
    double y = log10(x + exp(x-1)) - cos(2*x);
    return y;
}

double Error(double approx, double value){ // future proofing in case we are asked for more errors 
    double error = fabs(value - approx);
    error = (error / value) * 100;

    return error;
}

int main() {
    double zp = Bisection(fx, 0, 5, pow(10, -8), 32);
    printf("Zero Point: %g\n", zp);

    printf("\nSteps: \t Integral: \t Error:\n");
    for(int n = 10; n < 81; n = n * 2){
        double area = IntegralApproximation(zp, 5, n, fx);
        double err = Error(area, 4.94651175392);
        printf("%d \t %g \t %g%% \n", n, area, err);
    }
    
}