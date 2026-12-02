
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <stdexcept>
using namespace std;

struct Applicant {
    string name;
    int age;
    double monthlySalary;
    double existingObligations;
    double loanAmount;
    double annualInterestRate;
    int tenureMonths;
};

class EMICalculator {
private:
    double principal;
    double annualRate;
    int months;

public:
    EMICalculator(double p, double rate, int n) {
        if (p <= 0 || rate < 0 || n <= 0)
            throw invalid_argument("Invalid loan details!");

        principal = p;
        annualRate = rate;
        months = n;
    }

    double calculateEMI() {
        double r = annualRate / 1200;

        if (r == 0)
            return principal / months;

        double power = pow(1 + r, months);

        return (principal * r * power) / (power - 1);
    }

    double calculateEMI(double processingFee) {
        if (processingFee < 0)
            throw invalid_argument("Invalid processing fee!");

        double r = annualRate / 1200;
        double amount = principal + processingFee;

        if (r == 0)
            return amount / months;

        double power = pow(1 + r, months);

        return (amount * r * power) / (power - 1);
    }

    double calculateEMI(int moratoriumMonths) {
        if (moratoriumMonths < 0 || moratoriumMonths >= months)
            throw invalid_argument("Invalid moratorium period!");

        double r = annualRate / 1200;
        double adjustedPrincipal = principal;

        if (r != 0)
            adjustedPrincipal *= pow(1 + r, moratoriumMonths);

        int remainingMonths = months - moratoriumMonths;

        if (r == 0)
            return adjustedPrincipal / remainingMonths;

        double power = pow(1 + r, remainingMonths);

        return (adjustedPrincipal * r * power) / (power - 1);
    }

    double calculateTotalPayment() {
        return calculateEMI() * months;
    }

    double calculateTotalInterest() {
        return calculateTotalPayment() - principal;
    }

    void generateAmortizationSchedule() {
        double balance = principal;
        double emi = calculateEMI();
        double r = annualRate / 1200;

        cout << "\n========== AMORTIZATION SCHEDULE ==========\n";

        cout << left
             << setw(8) << "Month"
             << setw(16) << "Opening"
             << setw(14) << "EMI"
             << setw(14) << "Interest"
             << setw(14) << "Principal"
             << "Closing\n";

        for (int i = 1; i <= months; i++) {
            double opening = balance;
            double interest = balance * r;
            double principalPaid = emi - interest;
            double currentEMI = emi;

            if (i == months || principalPaid > balance) {
                principalPaid = balance;
                currentEMI = principalPaid + interest;
            }

            balance -= principalPaid;

            if (balance < 0.005)
                balance = 0;

            cout << fixed << setprecision(2)
                 << left
                 << setw(8) << i
                 << setw(16) << opening
                 << setw(14) << currentEMI
                 << setw(14) << interest
                 << setw(14) << principalPaid
                 << balance << "\n";
        }
    }

    void displayLoanDetails() {
        cout << fixed << setprecision(2);

        cout << "\n========== LOAN DETAILS ==========\n";
        cout << "Principal Amount : Rs. " << principal << endl;
        cout << "Annual Rate      : " << annualRate << "%\n";
        cout << "Tenure           : " << months << " months\n";
        cout << "Monthly EMI      : Rs. " << calculateEMI() << endl;
        cout << "Total Payment    : Rs. " << calculateTotalPayment() << endl;
        cout << "Total Interest   : Rs. " << calculateTotalInterest() << endl;
    }
};

class LoanApplication {
private:
    Applicant applicant;

    static constexpr double MAX_EMI_RATIO = 0.50;
    static constexpr double MIN_SALARY = 15000.0;
    static constexpr int MIN_AGE = 21;
    static constexpr int MAX_AGE = 60;

public:
    void inputApplicantDetails() {
        cout << "\n========== LOAN APPLICATION ==========\n";

        cout << "Enter applicant name: ";
        getline(cin >> ws, applicant.name);

        cout << "Enter age: ";
        cin >> applicant.age;

        cout << "Enter monthly salary: ";
        cin >> applicant.monthlySalary;

        cout << "Enter existing monthly obligations: ";
        cin >> applicant.existingObligations;

        cout << "Enter loan amount: ";
        cin >> applicant.loanAmount;

        cout << "Enter annual interest rate (%): ";
        cin >> applicant.annualInterestRate;

        cout << "Enter tenure (months): ";
        cin >> applicant.tenureMonths;
    }

    void validateInputs() {
        if (applicant.name.empty())
            throw invalid_argument("Applicant name cannot be empty!");

        if (applicant.age <= 0)
            throw invalid_argument("Invalid age!");

        if (applicant.monthlySalary <= 0)
            throw invalid_argument("Salary must be positive!");

        if (applicant.existingObligations < 0)
            throw invalid_argument("Invalid existing obligations!");

        if (applicant.loanAmount <= 0)
            throw invalid_argument("Loan amount must be positive!");

        if (applicant.annualInterestRate < 0)
            throw invalid_argument("Interest rate cannot be negative!");

        if (applicant.tenureMonths <= 0)
            throw invalid_argument("Invalid loan tenure!");
    }

    bool checkAgeEligibility() {
        return applicant.age >= MIN_AGE &&
               applicant.age <= MAX_AGE;
    }

    bool checkSalaryEligibility() {
        return applicant.monthlySalary >= MIN_SALARY;
    }

    bool checkEMIEligibility(double emi) {
        double availableIncome =
            applicant.monthlySalary -
            applicant.existingObligations;

        if (availableIncome <= 0)
            return false;

        return (emi + applicant.existingObligations)
               <= applicant.monthlySalary * MAX_EMI_RATIO;
    }

    bool checkLoanEligibility(double emi) {
        bool age = checkAgeEligibility();
        bool salary = checkSalaryEligibility();
        bool emiStatus = checkEMIEligibility(emi);

        cout << "\n========== ELIGIBILITY RESULT ==========\n";

        cout << "Age Eligibility    : "
             << (age ? "PASS" : "FAIL") << endl;

        cout << "Salary Eligibility : "
             << (salary ? "PASS" : "FAIL") << endl;

        cout << "EMI Eligibility    : "
             << (emiStatus ? "PASS" : "FAIL") << endl;

        return age && salary && emiStatus;
    }

    void displayApplicantDetails() {
        cout << "\n========== APPLICANT DETAILS ==========\n";

        cout << "Name                 : " << applicant.name << endl;
        cout << "Age                  : " << applicant.age << endl;
        cout << "Monthly Salary       : Rs. "
             << applicant.monthlySalary << endl;
        cout << "Existing Obligations : Rs. "
             << applicant.existingObligations << endl;
    }

    void processLoanApplication() {
        try {
            inputApplicantDetails();
            validateInputs();

            EMICalculator loan(
                applicant.loanAmount,
                applicant.annualInterestRate,
                applicant.tenureMonths
            );

            double emi = loan.calculateEMI();

            displayApplicantDetails();

            if (checkLoanEligibility(emi)) {
                cout << "\n*** LOAN APPLICATION APPROVED ***\n";

                loan.displayLoanDetails();

                cout << "\nGenerate amortization schedule? (1 = Yes, 0 = No): ";

                int choice;
                cin >> choice;

                if (choice == 1)
                    loan.generateAmortizationSchedule();
            }
            else {
                cout << "\n*** LOAN APPLICATION REJECTED ***\n";
            }
        }
        catch (const exception& e) {
            cout << "\nERROR: " << e.what() << endl;
            cout << "Loan application could not be processed.\n";
        }
    }
};

int main() {
    LoanApplication application;
    application.processLoanApplication();
    return 0;
}
