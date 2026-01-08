#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Employee
{
    int id;
    string name;
    double monthlySalary;
};

int main()
{
    vector<Employee> employees;
    int n;

    cout << "Enter number of employees: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        Employee e;

        cout << "Enter employee ID: ";
        cin >> e.id;

        cout << "Enter employee name: ";
        cin >> e.name;

        cout << "Enter monthly salary: ";
        cin >> e.monthlySalary;

        employees.push_back(e);
    }

    double limit;
    cout << "Enter yearly salary limit: ";
    cin >> limit;

    ofstream outFile("high_salary.txt");

    if (!outFile)
    {
        cout << "Error opening file for writing\n";
        return 0;
    }

    for (int i = 0; i < employees.size(); i++)
    {
        double yearlySalary = employees[i].monthlySalary * 12;

        if (yearlySalary > limit)
        {
            outFile << employees[i].id << " "
                    << employees[i].name << " "
                    << yearlySalary << endl;
        }
    }

    outFile.close();

    ifstream inFile("high_salary.txt");

    if (!inFile)
    {
        cout << "Error opening file for reading\n";
        return 0;
    }

    int id;
    string name;
    double yearlySalary;

    cout << "\nEmployees with high salary:\n";
    while (inFile >> id >> name >> yearlySalary)
    {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Yearly Salary: " << yearlySalary << endl;
        cout << "-------------------\n";
    }

    inFile.close();

    return 0;
}


