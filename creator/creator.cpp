#include <iostream>
#include <fstream>
#include <cstring>
#include "employee.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: creator <binfile> <num_records>\n";
        return 1;
    }

    const char* binfile = argv[1];
    int num_records = atoi(argv[2]);

    ofstream fout(binfile, ios::binary);
    if (!fout) {
        cerr << "Error creating binary file!\n";
        return 1;
    }

    for (int i = 0; i < num_records; ++i) {
        employee emp;
        cout << "Enter employee #" << (i + 1) << " (num name hours): ";
        cin >> emp.num >> emp.name >> emp.hours;

        emp.name[9] = '\0';

        fout.write((char*)&emp, sizeof(emp));
    }

    fout.close();
    return 0;
}
