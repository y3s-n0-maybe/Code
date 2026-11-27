//PY2105 Final Assignment
//Part d)-Runge-Kutta 4
//Header

#include <iostream>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include "gnuplot.cxx"
#include <vector>
using namespace std;

//constants	
const double G = 0.0000000000667; //Gravitation
const double RE = 6371000; //radius of the earth
const double ME = 5.972*pow(10, 24); //mass of the earth
const double pi = 2*acos(0.0); //pi
const double r = .25; //radius of the meteor
const double m = 100; //mass of the meteor
const double C = 0.5; //drag coefficient
const double A = pi*pow(r, 2); //cross sectional area
const double vimpact  = sqrt((2*G*ME)/RE);//impact velocity

double p(double h)
{
	double result;
	
	result = 1.3*exp(-h/8400);
	
	return result;
}

double f(double h, double v)
{
	double result;
	
	result = -((G*ME)/(pow((RE + h), 2)))+(1/(2*m))*(1.3*exp(-h/8400.0))*C*A*(v*v);
	
	return result;
}

int main()
{
	double step_arr[2] = {1, 5};
	for(double step : step_arr){

	double vi; // v i
	double vip; //v i+1
	double hi;
	double hip;
	double sum;
	double E;
	double I;
	
	vi = sqrt((2*G*ME)/(RE + 300000));
	hi = 300000;
	vip = 0;
	hip = 300000;
	
	//vectors
	int count = 0;
    int size = 50./step;
	vector<double> v_vec(size);
	vector<double> h_vec(size);
	vector<double> t_vec(size);
	
	v_vec[0] = vi;
	h_vec[0] = hi;
	t_vec[0] = 0;
	
	printf("boobs\n");
	cout<< "t | h | v\n";
	
	for(int n=1; hi >= 0 ; n++ )
	{
		double kone = f(hip, vi); 
		double ktwo = f(hip + step, vi + 0.5*kone*step); 
		double kthree = f(hip + 0.5*step, vi + 0.5*ktwo*step); 
		double kfour = f(hip + step, vi + kthree*step);
		vip = vi - (1.0/6.0)*(kone + 2*ktwo + 2*kthree + kfour)*step;
		hip = hi - vip*step;
		
		hi = hip;
		vi = vip;
		v_vec[n] = vip;
		h_vec[n] = hip;
		t_vec[n] = n * step;		
		
		cout<< n * step << " | " <<  hip << " | " << vip <<"\n";
		count++;
	} 
	printf("boobs\n");
	cout<< vimpact<<"\n";
	
	double t_arr[count+1];
    double h_arr[count+1];
    double v_arr[count+1];

    for(int i = 0; i <= count; i++)
    {
        t_arr[i] = t_vec[i];
        h_arr[i] = h_vec[i];
        v_arr[i] = v_vec[i];
    }

	string stepstr;
	if(step == 1){
		stepstr = "1";
	}else if (step == 5){
		stepstr = "5";
	}else if (step == 0.1){
		stepstr = "0.1";
	}
	
	string hfile = "qbe_rk4_h" + stepstr + ".jpg";
	string vfile = "qbe_rk4_v" + stepstr + ".jpg";

	printf("\n FILES BEING SAVED \n");
    gnuplot_one_function_general("Height against time", "lines", "t (s)", "h (m)", t_arr, h_arr, count+1, true, hfile, true, true, 0, t_arr[count]+1, 0, 300000);
    gnuplot_one_function_general("speed against time", "lines", "t (s)", "v (m/s)", t_arr, v_arr, count+1, true, vfile, true, true, 0, t_arr[count]+1, 8000, 12000);
    printf("\n FILES SAVED \n");

    for(int i = 1; i < count; i++){
		sum = sum + p(h_arr[i-1])*pow(v_arr[i-1], 3)*i;
	}
	
	I = p(h_arr[0])*pow(v_arr[0],3) + sum + p(h_arr[count])*pow(v_arr[count], 3);			
	E = (-C*A*0.5)*I;
	
	cout<< "\nDissipation Energy = " << E << "\n";
	cout<< "Final Kinetic Energy = " << 0.5*m*pow(v_arr[count], 2) << "\n";
	cout<< "Final Kinetic Energy without drag = " << 0.5*m*pow(sqrt((2*G*ME)/(RE)), 2) << "\n";
	}
}
