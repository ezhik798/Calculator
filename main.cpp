#include <iostream>
#include <string>

using namespace std;

int main()
{
    string virazhenie;

    while (true)
    {
        cout << "vvesti vurazhenie: ";
        if (!getline(cin, virazhenie))
            break;

        if ((virazhenie=="exit")|(virazhenie=="q")) //выход
            break;

        if (virazhenie.empty()) //пропуск пустой строки
            continue;

        cout << "vurazhenie: " << virazhenie << endl;
    }

    return 0;
}
