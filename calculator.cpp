#include "calculator.h"
#include "operacii.h"
#include <stack>
#include <cctype>
#include <stdexcept>

using namespace std;

void poschitat(stack<double>& chisla, stack<char>& operacii){
    if (operacii.empty() || chisla.empty())
        throw runtime_error("Oshibka v virazhenii");

    char znak=operacii.top();
    operacii.pop();

    if (znak=='~'){ //унарный минус
        chisla.top()=-chisla.top();
        return;
    }

    if (chisla.size()<2)
        throw runtime_error("Oshibka v virazhenii");

    double b=chisla.top(); //второе число
    chisla.pop();

    double a=chisla.top(); //первое число
    chisla.pop();

    chisla.push(vypolnit(a,b,znak)); //результат обратно в стек
}

double vichislit(const string& virazhenie){
    stack<double> chisla;
    stack<char> operacii;
    bool zhduChislo=true;

    for (int i=0; i<(int)virazhenie.size(); i++){
        char znak=virazhenie[i];
        if (isspace((unsigned char)znak))
            continue;

        if (isdigit((unsigned char)znak) || znak=='.'){
            if (!zhduChislo)
                throw runtime_error("Propushena operaciya");

            string chislo;
            //считываем число целиком
            while (i<(int)virazhenie.size() &&
                   (isdigit((unsigned char)virazhenie[i]) || virazhenie[i]=='.')){
                chislo+=virazhenie[i];
                i++;
            }

            if (chislo=="." || chislo.find('.')!=chislo.rfind('.'))
                throw runtime_error("Oshibka v chisle");

            chisla.push(stod(chislo));
            i--;
            zhduChislo=false;
        }
        else if (znak=='('){
            if (!zhduChislo)
                throw runtime_error("Propushena operaciya");
            operacii.push('(');
        }
        else if (znak==')'){
            if (zhduChislo)
                throw runtime_error("Oshibka v skobkah");

            while (!operacii.empty() && operacii.top()!='('){
                poschitat(chisla,operacii);
            }
            if (operacii.empty())
                throw runtime_error("Net otkrivayushey skobki");

            operacii.pop();
            zhduChislo=false;
        }
        else if (znak=='-' && zhduChislo){
            operacii.push('~'); //ждем число или скобку после минуса
        }
        else if (prioritet(znak)>0){
            if (zhduChislo)
                throw runtime_error("Propusheno chislo");

            while (!operacii.empty() && operacii.top()!='('){
                char verh=operacii.top();
                //степень считаем раньше унарного минуса
                if (verh=='~'){
                    if (znak=='^')
                        break;
                }
                else if (prioritet(verh)<prioritet(znak) ||
                        (prioritet(verh)==prioritet(znak) && znak=='^')){
                    break;
                }
                poschitat(chisla,operacii);
            }

            operacii.push(znak);
            zhduChislo=true;
        }
        else
            throw runtime_error("Neizvestniy simvol");
    }

    if (zhduChislo)
        throw runtime_error("Oshibka v virazhenii");

    //выполняем оставшиеся операции
    while (!operacii.empty()){
        if (operacii.top()=='(')
            throw runtime_error("Net zakrivayushey skobki");
        poschitat(chisla,operacii);
    }

    if (chisla.size()!=1)
        throw runtime_error("Oshibka v virazhenii");

    return chisla.top();
}
