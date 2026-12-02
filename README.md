# Loan Management and EMI Calculator

A console-based **C++ loan management project** that calculates Equated Monthly Instalments (EMI), checks basic applicant eligibility, and generates a month-by-month loan repayment schedule.

The project demonstrates core Object-Oriented Programming (OOP) concepts using classes, objects, structures, constructors, function overloading, and exception handling.

## Project File

```text
oops project.cpp
```

## Key Features

1. **EMI and loan calculations** — Calculates the monthly EMI, total repayment amount, and total interest using the reducing-balance EMI formula. It also provides overloaded EMI calculations for a processing fee and a moratorium period.
2. **Applicant eligibility assessment** — Checks the applicant's age, monthly salary, and EMI affordability against the eligibility rules configured in the program.
3. **Amortization schedule** — Displays each month's opening balance, EMI, interest component, principal component, and closing balance.

## How It Works

When the program runs, it:

1. Collects the applicant's name, age, monthly salary, existing monthly obligations, loan amount, annual interest rate, and loan tenure.
2. Validates the entered loan and applicant details.
3. Calculates the regular monthly EMI.
4. Checks the applicant against the program's age, salary, and EMI affordability rules.
5. Displays the applicant details and eligibility results.
6. If the applicant passes all checks, displays the loan summary and asks whether to generate the amortization schedule.

If an invalid value is detected, exception handling displays an error message and stops processing the application.

## EMI Formula

The regular EMI is calculated using the reducing-balance formula:

\[
EMI = \frac{P \times R \times (1+R)^N}{(1+R)^N-1}
\]

Where:

- `P` = Principal loan amount
- `R` = Monthly interest rate, calculated as `annual interest rate / 1200`
- `N` = Total number of monthly instalments

For a zero-interest loan, the program calculates EMI as `principal / tenure in months`.

The program also calculates:

- **Total repayment** = Monthly EMI × Number of months
- **Total interest** = Total repayment − Principal amount

## OOP Concepts Used

| Concept | How it is used |
|---|---|
| Classes and objects | `EMICalculator` and `LoanApplication` classes; objects are created in the program. |
| Structure | `Applicant` stores applicant and loan information. |
| Constructor | `EMICalculator` initializes the principal, annual interest rate, and tenure, and checks the loan values. |
| Function overloading | `calculateEMI()` has versions for regular EMI, EMI including a processing fee, and EMI after a moratorium period. |
| Static data members | `static constexpr` values define the eligibility limits. |
| Exception handling | `throw`, `try`, and `catch` handle invalid loan and applicant data. |
| Encapsulation | Loan-calculation data is stored in the private section of `EMICalculator`. |

## Eligibility Rules in This Project

The current program uses the following example rules:

| Check | Configured rule |
|---|---:|
| Minimum age | 21 years |
| Maximum age | 60 years |
| Minimum monthly salary | ₹15,000 |
| Maximum EMI plus existing obligations | 50% of monthly salary |

These values are defined in `LoanApplication` as `MIN_AGE`, `MAX_AGE`, `MIN_SALARY`, and `MAX_EMI_RATIO`. They are **project-specific example limits**, not universal lending rules or a guarantee of approval by a bank.

## Requirements

- A C++ compiler that supports C++11 or later
- Standard C++ library
- Terminal or command prompt

The program uses these standard headers:

- `<iostream>`
- `<iomanip>`
- `<cmath>`
- `<string>`
- `<stdexcept>`

## Compile and Run

Open a terminal in the folder containing `oops project.cpp`.

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra "oops project.cpp" -o loan_planner
./loan_planner
```

### Windows (MinGW-w64)

```bash
g++ -std=c++11 -Wall -Wextra "oops project.cpp" -o loan_planner.exe
.\loan_planner.exe
```

If your source file is in another directory, first navigate to that directory or provide the full path to the source file.

## Input Details

The program asks for:

| Input | Description |
|---|---|
| Applicant name | Name of the loan applicant |
| Age | Applicant's age in years |
| Monthly salary | Applicant's monthly income |
| Existing obligations | Existing monthly loan or debt payments |
| Loan amount | Principal amount requested |
| Annual interest rate | Yearly interest rate in percent |
| Tenure | Repayment period in months |

## Notes and Scope

- The processing-fee and moratorium calculations are available as overloaded `calculateEMI()` methods. The current interactive application flow does not ask the user for a processing fee or moratorium period.
- The standard loan summary and amortization schedule use the regular EMI calculation.
- The moratorium overload assumes interest is compounded monthly and added to the principal during the moratorium period.
- The processing-fee overload assumes the fee is added to the financed principal.
- The program is an educational OOP project. Its eligibility rules are simplified examples and should not be used as an actual bank lending decision system.
- The program currently displays results in the console; it does not save applications or repayment schedules to a file.
