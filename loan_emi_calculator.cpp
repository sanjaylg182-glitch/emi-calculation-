
#include <iostream>
#include <cmath>
using namespace std;

class EMICalculator {
public:

    // Basic EMI Calculation
    double calculateEMI(double principal, double rate, double years) {
        double r = rate / 1200;
        double n = years * 12;

        double emi = principal * r * pow(1 + r, n) /
                     (pow(1 + r, n) - 1);

        return emi;
    }

    // EMI Calculation with Processing Fee
    double calculateEMI(double principal, double rate, double years, double fee) {
        principal = principal + fee;

        double r = rate / 1200;
        double n = years * 12;

        double emi = principal * r * pow(1 + r, n) /
                     (pow(1 + r, n) - 1);

        return emi;
    }

    // EMI Calculation with Moratorium
    double calculateEMI(double principal, double rate, double years, int moratorium) {
        double r = rate / 1200;

        // Add interest during moratorium
        principal = principal * pow(1 + r, moratorium);

        double n = (years * 12) - moratorium;

        double emi = principal * r * pow(1 + r, n) /
                     (pow(1 + r, n) - 1);

        return emi;
    }
};

int main() {
    EMICalculator obj;

    double principal, rate, years;
    double fee, emi;
    int moratorium;

    // Input and Validation
    while (true) {
        try {
            cout << "\n===== LOAN EMI CALCULATOR =====\n";

            cout << "Enter Loan Amount: ";
            if (!(cin >> principal) || principal <= 0)
                throw -1;

            cout << "Enter Interest Rate: ";
            if (!(cin >> rate) || rate <= 0)
                throw -1;

            cout << "Enter Loan Duration (years): ";
            if (!(cin >> years) || years <= 0)
                throw -1;

            cout << "Enter Processing Fee (0 for none): ";
            if (!(cin >> fee) || fee < 0)
                throw -1;

            cout << "Enter Moratorium Months (0 for none): ";
            if (!(cin >> moratorium) || moratorium < 0)
                throw -1;

            if (moratorium >= years * 12)
                throw -1;

            break;
        }
        catch (int error) {
            cout << "\nWrong Input! Please enter valid values.\n";

            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    // EMI Calculation
    if (fee == 0 && moratorium == 0) {
        emi = obj.calculateEMI(principal, rate, years);
    }
    else if (fee > 0 && moratorium == 0) {
        emi = obj.calculateEMI(principal, rate, years, fee);
    }
    else if (fee == 0 && moratorium > 0) {
        emi = obj.calculateEMI(principal, rate, years, moratorium);
    }
    else {
        emi = obj.calculateEMI(principal + fee, rate, years, moratorium);
    }

    // Display Result
    cout << "\n===== LOAN DETAILS =====\n";
    cout << "Loan Amount: " << principal << endl;
    cout << "Interest Rate: " << rate << "%" << endl;
    cout << "Loan Duration: " << years << " years" << endl;
    cout << "Processing Fee: " << fee << endl;
    cout << "Moratorium: " << moratorium << " months" << endl;

    cout << "\nMonthly EMI: " << emi << endl;

    return 0;
}
