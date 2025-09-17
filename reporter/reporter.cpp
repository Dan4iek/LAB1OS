#include <iostream>
#include <fstream>
#include <iomanip>
#include "employee.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cout << "Usage: reporter <binfile> <reportfile> <rate>\n";
        return 1;
    }

    const char* binfile = argv[1];
    const char* reportfile = argv[2];
    double rate = atof(argv[3]);

    ifstream fin(binfile, ios::binary);
    if (!fin) {
        cerr << "Error opening binary file!\n";
        return 1;
    }

    ofstream fout(reportfile);
    if (!fout) {
        cerr << "Error opening report file!\n";
        return 1;
    }

    fout << "Отчет по файлу \"" << binfile << "\"\n";
    fout << left << setw(10) << "Num"
        << setw(12) << "Name"
        << setw(10) << "Hours"
        << setw(10) << "Salary" << "\n";

    employee emp;
    while (fin.read((char*)&emp, sizeof(emp))) {
        double salary = emp.hours * rate;
        fout << left << setw(10) << emp.num
            << setw(12) << emp.name
            << setw(10) << emp.hours
            << setw(10) << salary << "\n";
    }

    fin.close();
    fout.close();
    return 0;
}
