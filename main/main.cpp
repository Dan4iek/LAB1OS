#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include "employee.h"

using namespace std;

int main()
{
    string binFile, reportFile;
    int count;
    double rate;

    cout << "Enter binary file name: ";
    cin >> binFile;
    cout << "Enter number of records: ";
    cin >> count;

    string creatorCmd = "creator.exe " + binFile + " " + to_string(count);

    STARTUPINFOA si; 
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi;

    if (!CreateProcessA(NULL, (LPSTR)creatorCmd.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) 
    {
        cerr << "Failed to start Creator!\n";
        return 1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    ifstream fin(binFile, ios::binary);
    if (!fin) {
        cerr << "Error opening binary file!\n";
        return 1;
    }

    employee emp;
    cout << "\nBinary file content:\n";
    while (fin.read((char*)&emp, sizeof(emp))) {
        cout << emp.num << " " << emp.name << " " << emp.hours << "\n";
    }
    fin.close();

    cout << "\nEnter report file name: ";
    cin >> reportFile;
    cout << "Enter rate per hour: ";
    cin >> rate;

    string reporterCmd = "reporter.exe " + binFile + " " + reportFile + " " + to_string(rate);

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    if (!CreateProcessA(NULL, (LPSTR)reporterCmd.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        cerr << "Failed to start Reporter!\n";
        return 1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    ifstream fout(reportFile);
    if (!fout) {
        cerr << "Error opening report file!\n";
        return 1;
    }

    cout << "\nReport content:\n";
    string line;
    while (getline(fout, line)) {
        cout << line << "\n";
    }
    fout.close();

    return 0;
}
