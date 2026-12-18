#include <iostream>
#include <string>
#include <stdexcept>
#include "calculator.h"

using namespace std;

int main(){
    string virazhenie;

    while (true){
        cout << "vvesti virazhenie: ";
        if (!getline(cin, virazhenie))
            break;

        if (virazhenie=="exit" || virazhenie=="q") //выход
            break;

        if (virazhenie.empty()) //пропуск пустой строки
            continue;

        try{
            double rezultat=vichislit(virazhenie);
            cout << "rezultat: " << rezultat << endl;
        }
        catch (const exception& e){
            cout << "oshibka: " << e.what() << endl;
        }
    }

    return 0;
}
