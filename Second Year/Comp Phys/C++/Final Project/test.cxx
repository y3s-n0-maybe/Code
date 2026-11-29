#include "0header.cxx"
using namespace std;

/*double dy(double x, double y){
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
}*/

void MathVecTest(MathVec mv){
    cout << mv.ToString() << ", " << mv.Mag() << ", " << mv.Angle() << "\n";
}

int main(){
    cout << saturn.name;
    cout << ss[1].name;
}