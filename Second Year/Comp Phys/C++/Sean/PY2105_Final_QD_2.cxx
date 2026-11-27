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
const double r = 50; //radius of the meteor
const double m = 100000000; //mass of the meteor
const double C = 0.5; //drag coefficient
const double A = pi*pow(r, 2); //cross sectional area
const double vimpact  = sqrt((2*G*ME)/RE);//impact velocity

double f(double h, double v)
{
	double result;
	
	result = -((G*ME)/(pow((RE + h), 2)))+(1/(2*m))*(1.3*exp(-h/8400.0))*C*A*(v*v);
	
	return result;
}

int main()
{
	double step_arr[3] = {5, 1, 0.1};
	for(double step : step_arr){

	double vi; // v i
	double vip; //v i+1
	double hi;
	double hip;
	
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
	
	cout<< "t | h | v\n";
	
	for(int n=1; hi > 0 ; n++ )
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
		
		cout<< n << " | " <<  hip << " | " << vip <<"\n";
		count++;
	} 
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
	
	string hfile = "qd2_h" + stepstr + ".jpg";
	string vfile = "qd2_v" + stepstr + ".jpg";

    gnuplot_one_function_general("Height against time", "lines", "t (s)", "h (m)", t_arr, h_arr, count+1, true, hfile, true, true, 0, t_arr[count]+1, 0, 300000);
    gnuplot_one_function_general("speed against time", "lines", "t (s)", "v (m/s)", t_arr, v_arr, count+1, true, vfile, true, true, 0, t_arr[count]+1, 7500, 12000);
	}
}
