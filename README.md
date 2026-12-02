# Loan EMI Calculator and Eligibility Checker

A console-based C++ project that calculates the Equated Monthly Instalment (EMI) for a loan and checks whether an applicant meets the project's basic eligibility conditions. For eligible applicants, it displays the loan summary and can generate a month-by-month amortization schedule.

## Features

- Accepts applicant details, including name, age, monthly salary and existing monthly obligations.
- Accepts loan details, including principal amount, annual interest rate and tenure in months.
- Calculates monthly EMI, total repayment amount and total interest payable.
- Checks age, minimum salary and EMI affordability conditions separately.
- Approves or rejects the application based on all three eligibility checks.
- Optionally generates an amortization schedule showing opening balance, EMI, interest, principal repaid and closing balance for each month.
- Validates numeric input and handles invalid loan details using exception handling.
- Handles a zero-interest loan separately to avoid division by zero in the EMI formula.

## Eligibility Conditions Used

The program uses the following fixed conditions:

| Condition | Rule |
|---|---|
| Age | Applicant must be between 21 and 60 years old, inclusive. |
| Minimum monthly salary | At least Rs. 15,000. |
| EMI affordability | Proposed EMI plus existing monthly obligations must not exceed 50% of monthly salary. |

An application is approved only when all three conditions pass. These are sample rules defined in the project, not official eligibility criteria for any bank or lender.

## EMI Formula

For a loan with a positive monthly interest rate:

\[
EMI = \frac{P \times r \times (1+r)^n}{(1+r)^n-1}
\]

Where:

- `P` = principal loan amount
- `r` = monthly interest rate, calculated as `annual interest rate / 1200`
- `n` = loan tenure in months

For a zero-interest loan, the program uses:

\[
EMI = \frac{P}{n}
\]

## C++ Concepts Used

| Concept | How it is used |
|---|---|
| Classes and objects | `EMICalculator` and `LoanApplication` are classes; objects are created in `main()` and during application processing. |
| Structures | The `Applicant` structure groups the applicant's data. |
| Constructors | `EMICalculator` uses a parameterized constructor to initialize and validate loan details. |
| Function templates | `readNumber<T>()` is a function template used to read different numeric types. |
| Exception handling | `throw`, `try`, and `catch` handle invalid loan details and input validation errors. |
| Static data members | `LoanApplication` defines static `constexpr` eligibility constants. |
| Constant member functions | Several member functions, such as `calculateEMI()` and the eligibility checks, are marked `const`. |
| Encapsulation | Class data is kept private and accessed through public member functions. |
| Conditional statements and loops | `if` statements check validity and eligibility; `while` and `for` loops handle input and the amortization schedule. |
| Input/output and formatting | `cin`, `cout`, `iomanip`, `setw()` and `setprecision()` handle console input and formatted output. |

## Checklist Mapping

This table maps the topics shown in the project checklist to this source code.

| Checklist topic | Status |
|---|---|
| Classes and Objects | Used |
| Structures | Used |
| Function Overloading | Not used |
| Dynamic Memory Allocation | Not used |
| Array of Objects | Not used |
| Constructors | Used |
| Destructors | No user-defined destructor; compiler-generated destructors are used |
| Friend Function | Not used |
| `this` Pointer | Not used explicitly |
| Constant Data Members / Member Functions | `const` member functions are used; no `const` data members are declared |
| Static Data Members / Member Functions | Static data members are used; no static member functions are declared |
| Inheritance | Not used |
| Function Overriding | Not used |
| Virtual Functions | Not used |
| Operator Overloading | Not used |
| Function Templates | Used |
| Class Templates | Not used |
| Exception Handling | Used |
| File Handling | Not used; input and output are through the console |

## Requirements

- A C++ compiler that supports C++11 or later, such as `g++`.

## Compile and Run

On Linux or macOS:

```bash
g++ -std=c++11 loan_emi_calculator.cpp -o loan_emi_calculator
./loan_emi_calculator
```

On Windows with MinGW:

```bash
g++ -std=c++11 loan_emi_calculator.cpp -o loan_emi_calculator.exe
.\loan_emi_calculator.exe
```

## Project Files

- `loan_emi_calculator.cpp` — complete C++ source code.
- `README.md` — project overview, features, formulas, and concepts used.
