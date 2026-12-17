#include "calculator.h"
#include <stack>
#include <cctype>

using namespace std;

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
    }

    return 0;
}
