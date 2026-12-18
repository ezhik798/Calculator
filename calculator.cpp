#include "calculator.h"
#include "operacii.h"
#include <stack>
#include <cctype>
#include <stdexcept>

using namespace std;

void poschitat(stack<double>& chisla, stack<char>& operacii){
    if (chisla.size()<2 || operacii.empty())
        throw runtime_error("Oshibka v virazhenii");

    double b=chisla.top(); //второе число
    chisla.pop();

    double a=chisla.top(); //первое число
    chisla.pop();

    char znak=operacii.top();
    operacii.pop();

    chisla.push(vypolnit(a,b,znak)); //результат обратно в стек
}

double vichislit(const string& virazhenie){
    stack<double> chisla; //стек чисел
    stack<char> operacii; //стек операций

    for (int i=0; i<(int)virazhenie.size(); i++){
        if (virazhenie[i]==' ') //пропускаем пробелы
            continue;

        if (isdigit(virazhenie[i]) || virazhenie[i]=='.'){
            string chislo;

            //считываем число целиком
            while (i<(int)virazhenie.size() && (isdigit(virazhenie[i]) || virazhenie[i]=='.')){
                chislo+=virazhenie[i];
                i++;
            }

            chisla.push(stod(chislo));
            i--;
        }

        else if (virazhenie[i]=='('){
            operacii.push('(');
        }
        else if (virazhenie[i]==')'){
            //считаем все до открывающей скобки
            while (!operacii.empty() && operacii.top()!='('){
                poschitat(chisla,operacii);
            }

            if (operacii.empty())
                throw runtime_error("Net otkrivayushey skobki");

            operacii.pop(); //удаляем открывающую скобку
        }

        else if (prioritet(virazhenie[i])>0){
            char znak=virazhenie[i];

            //выполняем операции с большим или равным приоритетом
            while (!operacii.empty() && (prioritet(operacii.top())>prioritet(znak) || (prioritet(operacii.top())==prioritet(znak) && znak!='^'))){
                poschitat(chisla,operacii);
            }

            operacii.push(znak);
        }
    }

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
