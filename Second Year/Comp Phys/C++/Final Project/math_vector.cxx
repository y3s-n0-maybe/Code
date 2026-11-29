#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <iostream>
using namespace std;

class MathVec{
    private:
        int size;
        vector<double> vec;
    public:
        MathVec(){}
        MathVec(vector<double>, int);
        MathVec(int, double);
        MathVec(vector<double>);

        int Size(){
            return size;
        }

        double Mag();
        double Angle(int, int);
        void Set(int, double, bool);
        string ToString(int);

        MathVec operator*(double);
        MathVec operator+(MathVec);
        MathVec operator-(MathVec);
        operator*=(double);
        operator+=(MathVec);
        operator-=(MathVec);
        double operator()(int);
};

double MathVec::operator()(int i){
    if(i < size){
        return this->vec[i];
    }else {
        printf("\nWarning: %d is out of bounds\n", i);
        return nan("");
    }
}

double pt(double x, double n){
    return x * pow(10, n);
}

void MathVec::Set(int index, double value, bool resize = false){
    if(index < size){
        vec[index] = value;
    }
    else if (resize = true){
        vec[index] = value;
        size = index;
    }
    else{
        printf("\nWarning: %d is out of bounds\n", index);
    }
}

MathVec::MathVec(int size, double val = 0){
    vector<double> vec(size, val);
    this->size = size;
    this->vec = vec;
}

MathVec::MathVec(vector<double> vals, int size){
    *this = MathVec(size);
    for(int i = 0; i < Size(); i++){
        Set(i, vals[i]);
    }
}

MathVec::MathVec(vector<double> vec){
    this->size = vec.size();
    this->vec = vec;
}

MathVec MathVec::operator*(double n){
    MathVec result = *this;
    double val;
    for(int i = 0; i < Size(); i++){
        val = this->operator()(i) * n;
        result.Set(i, val);
    }
    return result;
}

MathVec::operator*=(double n){
    double val;
    for(int i = 0; i < Size(); i++){
        val = this->operator()(i) * n;
        this->Set(i, val);
    }
}

MathVec MathVec::operator+(MathVec vec){
    MathVec result(1);
    if(Size() < vec.Size()){
        result = vec;
        for(int i = 0; i < Size(); i++){
            result.Set(i, this->operator()(i) + vec(i));
        }
    }
    else if(Size() >= vec.Size()){
        result = *this;
        for(int i = 0; i < vec.Size(); i++){
            result.Set(i, result(i) + vec(i));
        }
    }
    return result;
}

MathVec::operator+=(MathVec vec){
    if(Size() < vec.Size()){
        MathVec result = vec;
        for(int i = 0; i < Size(); i++){
            result.Set(i, this->operator()(i) + vec(i));
        }
        *this = result;
    }
    else if(Size() >= vec.Size()){
        for(int i = 0; i < vec.Size(); i++){
            this->Set(i, this->operator()(i) + vec(i));
        }
    }
}

MathVec MathVec::operator-(MathVec vec){
    MathVec result(1);
    if(Size() < vec.Size()){
        result = vec;
        for(int i = 0; i < Size(); i++){
            result.Set(i, this->operator()(i) - vec(i));
        }
    }
    else if(Size() >= vec.Size()){
        result = *this;
        for(int i = 0; i < vec.Size(); i++){
            result.Set(i, result(i) - vec(i));
        }
    }
    return result;
}

MathVec::operator-=(MathVec vec){
    if(Size() < vec.Size()){
        MathVec result = vec;
        for(int i = 0; i < Size(); i++){
            result.Set(i, this->operator()(i) - vec(i));
        }
        *this = result;
    }
    else if(Size() >= vec.Size()){
        for(int i = 0; i < vec.Size(); i++){
            this->Set(i, this->operator()(i) - vec(i));
        }
    }
}


double MathVec::Mag(){
    double sum = 0;
    for(int i = 0; i < size; i++){
        sum += this->operator()(i) * this->operator()(i);
    }
    return sqrt(sum);
}

double MathVec::Angle(int xindex = 0, int yindex = 1){
    return atan2(this->operator()(xindex), this->operator()(yindex));
}

string MathVec::ToString(int precision = 0){
    string str = "[";
    char val[50];
    string charrier;
    string format = "%." + to_string(precision) + "f";
    for(int i = 0; i < Size() - 1; i++){
        sprintf(val, format.c_str(), this->operator()(i));
        charrier = val;
        str += charrier + ", ";
    }
    sprintf(val, format.c_str(), this->operator()(size - 1));
    charrier = val;
    str += charrier + "]"; 
    return str;
}

double DotProd(MathVec a, MathVec b){
    if(a.Size() != b.Size()){
        printf("Vectors not equal\n");
        return nan("");
    }

    double result = 0;

    for(int i = 0; i < a.Size(); i++){
        result += a(i) * b(i);
    }

    return result;
}

MathVec CrossProd3D(MathVec a, MathVec b){
    if(a.Size() != b.Size()){
        printf("Vectors not equal\n");
        return MathVec(0);
    }
    else if (a.Size() != 3){
        printf("Vectors not 3D\n");
        return MathVec(0);
    }
    
    MathVec result(3);
    double x = (a(1) * b(2)) - (a(2) * b(1));
    double y = (a(2) * b(0)) - (a(0) * b(2));
    double z = (a(0) * b(1)) - (a(1) * b(0));
    result.Set(0, x);
    result.Set(1, y);
    result.Set(2, z);

    return result;
}