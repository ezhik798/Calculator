#include "proverka.h"
#include "operacii.h"
#include <cctype>
#include <stdexcept>

using namespace std;

void proveritSimvol(char znak, bool zhduChislo){
    if (isdigit((unsigned char)znak) || znak=='.' || znak=='('){
        if (!zhduChislo)
            throw runtime_error("Propushena operaciya");
    }
    else if (znak==')'){
        if (zhduChislo)
            throw runtime_error("Oshibka v skobkah");
    }
    else if (prioritet(znak)>0){
        //минус может стоять перед числом
        if (zhduChislo && znak!='-')
            throw runtime_error("Propusheno chislo");
    }
    else
        throw runtime_error("Neizvestniy simvol");
}

double proveritChislo(const string& chislo){
    //одна точка без цифр или несколько точек
    if (chislo=="." || chislo.find('.')!=chislo.rfind('.'))
        throw runtime_error("Oshibka v chisle");

    try{
        return stod(chislo);
    }
    catch (const out_of_range&){
        throw runtime_error("Chislo vne diapazona");
    }
}
