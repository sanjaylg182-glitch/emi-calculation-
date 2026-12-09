#include <iostream>
#include <cmath>
#include <string>
using namespace std;

// Applicant Structure
struct Applicant {
    string name;
    int age;
    double monthlyIncome;
    double existingObligations;
};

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

// Loan Application Class
class LoanApplication {
private:
    const double MAX_EMI_RATIO = 0.40;

    // Interest Rate Slabs
    const double RATE_SLAB_1 = 8.5;
    const double RATE_SLAB_2 = 10.0;
    const double RATE_SLAB_3 = 12.0;

public:

    // Check Applicant Eligibility
    bool checkEligibility(Applicant a, double emi) const {
        double totalMonthlyPayment = emi + a.existingObligations;
        double maximumAllowed = a.monthlyIncome * MAX_EMI_RATIO;

        cout << "\n===== ELIGIBILITY DETAILS =====\n";
        cout << "Monthly Income: " << a.monthlyIncome << endl;
        cout << "Existing Obligations: " << a.existingObligations << endl;
        cout << "New Loan EMI: " << emi << endl;
        cout << "Total Monthly Payments: " << totalMonthlyPayment << endl;
        cout << "Maximum Allowed Payments: " << maximumAllowed << endl;

        if (a.age < 21 || a.age > 60) {
            cout << "\nLoan Rejected: Age criteria not satisfied.\n";
            return false;
        }

        if (totalMonthlyPayment > maximumAllowed) {
            cout << "\nLoan Rejected: EMI exceeds 40% of monthly income.\n";
            return false;
        }

        cout << "\nLoan Approved: Applicant is eligible.\n";
        return true;
    }

    // Display Interest Rate Slab
    void displayRateSlab(double rate) const {
        cout << "\nInterest Rate Slab: ";

        if (rate <= RATE_SLAB_1)
            cout << "Slab 1 (Up to " << RATE_SLAB_1 << "%)";
        else if (rate <= RATE_SLAB_2)
            cout << "Slab 2 (Up to " << RATE_SLAB_2 << "%)";
        else if (rate <= RATE_SLAB_3)
            cout << "Slab 3 (Up to " << RATE_SLAB_3 << "%)";
        else
            cout << "Above standard slabs";

        cout << endl;
    }

    // Display up to the first 12 repayment months
    void displayAmortization(double principal, double rate,
                             double emi, int moratorium,
                             int totalMonths) const {
        double r = rate / 1200;

        // Add interest accumulated during the moratorium
        principal = principal * pow(1 + r, moratorium);

        int remainingMonths = totalMonths - moratorium;
        int monthsToDisplay = remainingMonths < 12 ? remainingMonths : 12;

        cout << "\n===== AMORTIZATION SCHEDULE =====\n";
        cout << "Month\tEMI\t\tInterest\tPrincipal\tBalance\n";
        cout << "---------------------------------------------------------------\n";

        for (int i = 1; i <= monthsToDisplay; i++) {
            double interest = principal * r;
            double principalPaid = emi - interest;

            // Prevent the final payment from reducing balance below zero
            if (principalPaid > principal)
                principalPaid = principal;

            principal = principal - principalPaid;

            cout << (i + moratorium) << "\t"
                 << emi << "\t"
                 << interest << "\t"
                 << principalPaid << "\t"
                 << principal << endl;
        }
    }
};

int main() {
    EMICalculator obj;
    LoanApplication application;
    Applicant applicant;

    double principal, rate, years;
    double fee, emi;
    int moratorium;

    // Stage 1: Collect and validate applicant details
    while (true) {
        try {
            cout << "\n===== APPLICANT DETAILS =====\n";

            cout << "Enter Applicant Name: ";
            if (!(cin >> applicant.name))
                throw -1;

            cout << "Enter Applicant Age: ";
            if (!(cin >> applicant.age) || applicant.age <= 0)
                throw -1;

            // Reject immediately if the age criteria are not satisfied
            if (applicant.age < 21 || applicant.age > 60) {
                cout << "\nLoan Rejected: Age criteria not satisfied.\n";
                return 0;
            }

            cout << "Enter Monthly Salary: ";
            if (!(cin >> applicant.monthlyIncome) ||
                applicant.monthlyIncome <= 0)
                throw -1;

            cout << "Enter Existing Monthly Obligations: ";
            if (!(cin >> applicant.existingObligations) ||
                applicant.existingObligations < 0)
                throw -1;

            // Existing obligations at or above 40% leave no room for a new EMI
            if (applicant.existingObligations >=
                applicant.monthlyIncome * 0.40) {
                cout << "\nLoan Rejected: Existing obligations already "
                     << "reach or exceed 40% of monthly income.\n";
                return 0;
            }

            break;
        }
        catch (int error) {
            cout << "\nWrong Input! Please enter valid applicant details.\n";
            if (cin.eof())
                return 0;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    // Stage 2: Ask for loan details only after preliminary eligibility passes
    while (true) {
        try {
            cout << "\n===== LOAN DETAILS =====\n";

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
            cout << "\nWrong Input! Please enter valid loan details.\n";
            if (cin.eof())
                return 0;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    // Stage 3: Calculate EMI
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

    // Stage 4: Display loan details
    cout << "\n===== LOAN DETAILS =====\n";
    cout << "Applicant Name: " << applicant.name << endl;
    cout << "Applicant Age: " << applicant.age << endl;
    cout << "Loan Amount: " << principal << endl;
    cout << "Interest Rate: " << rate << "%" << endl;
    cout << "Loan Duration: " << years << " years" << endl;
    cout << "Processing Fee: " << fee << endl;
    cout << "Moratorium: " << moratorium << " months" << endl;
    cout << "\nMonthly EMI: " << emi << endl;

    // Stage 5: Display interest-rate slab
    application.displayRateSlab(rate);

    // Stage 6: Final eligibility check using the calculated EMI
    bool eligible = application.checkEligibility(applicant, emi);

    // End the program immediately if the calculated EMI causes rejection
    if (!eligible) {
        return 0;
    }

    // Stage 7: Display amortization only for an eligible applicant
    int totalMonths = static_cast<int>(years * 12);
    double financedAmount = principal + fee;

    application.displayAmortization(
        financedAmount, rate, emi, moratorium, totalMonths
    );

    return 0;
}
