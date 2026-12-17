#include "operacii.h"
#include <cmath>
#include <stdexcept>

using namespace std;

int prioritet(char znak){
    if (znak=='+' || znak=='-')
        return 1;
    if (znak=='*' || znak=='/')
        return 2;
    if (znak=='^')
        return 3;

    return 0;
}

double vypolnit(double a, double b, char znak){
    double rezultat;

    switch (znak){
        case '+': rezultat=a+b; break;
        case '-': rezultat=a-b; break;
        case '*': rezultat=a*b; break;
        case '/':
            if (b==0)
                throw runtime_error("Delenie na nol");
            rezultat=a/b;
            break;
        case '^':
            rezultat=pow(a,b); //возведение в степень
            break;
        default:
            throw runtime_error("Neizvestnaya operaciya");
    }

    if (!isfinite(rezultat))
        throw runtime_error("Oshibka vichisleniya");

    return rezultat;
}
