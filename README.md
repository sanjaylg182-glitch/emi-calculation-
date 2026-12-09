# C++ Loan EMI Calculator & Eligibility Checker

A console-based C++ application that calculates monthly loan EMIs, checks an applicant's basic eligibility, identifies the entered interest-rate slab, and prints the first 12 months of an amortization schedule.

The project demonstrates practical use of **structures, classes, function overloading, exception handling, conditional logic, loops, and mathematical calculations** in C++.

> **Note:** This is an educational/demo program. Its eligibility rules and interest-rate slabs are fixed in the source code and are not a substitute for a bank's actual loan assessment.

---

## Contents

- [Features](#features)
- [How the program works](#how-the-program-works)
- [EMI calculation](#emi-calculation)
- [Eligibility rules](#eligibility-rules)
- [Interest-rate slabs](#interest-rate-slabs)
- [Amortization schedule](#amortization-schedule)
- [Input validation and exception handling](#input-validation-and-exception-handling)
- [Project structure](#project-structure)
- [Requirements](#requirements)
- [Build and run](#build-and-run)
- [Example input](#example-input)
- [C++ concepts demonstrated](#c-concepts-demonstrated)
- [Current limitations](#current-limitations)
- [Possible improvements](#possible-improvements)

---

## Features

- **Basic EMI calculation** using the loan amount, annual interest rate, and loan duration.
- **Processing-fee support:** adds the processing fee to the amount used for the EMI calculation.
- **Moratorium support:** compounds interest during the moratorium period and calculates the EMI over the remaining repayment months.
- **Combined fee and moratorium support** when both options are entered.
- **Applicant eligibility check** based on age and the applicant's total monthly payment obligations.
- **Interest-rate slab display** for the entered annual interest rate.
- **Amortization schedule** showing the EMI, interest portion, principal portion, and remaining balance for up to the first 12 repayment months.
- **Input validation** for invalid, non-numeric, zero, or negative values where applicable.
- **Retry loops** that allow the user to re-enter invalid applicant or loan details.

## How the program works

The application follows these stages:

1. **Collect applicant details** — name, age, monthly income, and existing monthly obligations.
2. **Perform preliminary checks** — reject applicants outside the permitted age range, or whose existing obligations already reach 40% of their income.
3. **Collect loan details** — loan amount, annual interest rate, duration, processing fee, and moratorium period.
4. **Calculate the EMI** — select the appropriate overloaded `calculateEMI()` function based on the fee and moratorium values.
5. **Display loan information** — show the applicant's details, loan inputs, and calculated monthly EMI.
6. **Display the interest-rate slab** — classify the entered rate using the configured thresholds.
7. **Perform the final eligibility check** — include the proposed EMI along with existing obligations.
8. **Display the amortization schedule** — only when the applicant passes the final eligibility check.

The program exits as soon as an early rejection condition is met. If an input is invalid, it displays an error and asks for the details again.

## EMI calculation

The program uses the standard reducing-balance EMI formula:

\[
EMI = \frac{P \times r \times (1+r)^n}{(1+r)^n - 1}
\]

Where:

| Symbol | Meaning |
|---|---|
| `P` | Amount being financed |
| `r` | Monthly interest rate, expressed as a decimal |
| `n` | Number of monthly repayment instalments |
| `EMI` | Fixed monthly instalment calculated by the formula |

The annual percentage rate is converted to a monthly decimal rate in the code:

```cpp
double r = rate / 1200;
```

The repayment duration is converted from years to months:

```cpp
double n = years * 12;
```

### The three overloaded `calculateEMI()` functions

The `EMICalculator` class contains three versions of `calculateEMI()`. C++ chooses the matching overload based on the arguments supplied.

| Function | Purpose |
|---|---|
| `calculateEMI(principal, rate, years)` | Calculates a standard EMI without a processing fee or moratorium. |
| `calculateEMI(principal, rate, years, fee)` | Adds the processing fee to the principal before calculating EMI. |
| `calculateEMI(principal, rate, years, moratorium)` | Adds the interest accumulated during the moratorium to the principal, then calculates EMI over the remaining months. |

For a moratorium of `m` months, the code first capitalizes the interest:

\[
P_{adjusted} = P \times (1+r)^m
\]

It then calculates the EMI over the remaining repayment period:

\[
n = (years \times 12) - m
\]

When **both** a processing fee and a moratorium are entered, `main()` adds the fee to the principal before calling the moratorium overload. This means the fee is included in the amount on which moratorium interest is calculated.

## Eligibility rules

The `LoanApplication` class applies the following fixed rules.

### 1. Age requirement

The applicant must be between **21 and 60 years old**, inclusive.

```cpp
if (a.age < 21 || a.age > 60)
```

Applicants outside this range are rejected.

### 2. Maximum monthly payment limit

The program limits total monthly payments to **40% of monthly income**.

\[
MaximumAllowed = MonthlyIncome \times 0.40
\]

It adds the proposed loan EMI to the applicant's existing monthly obligations:

\[
TotalMonthlyPayment = EMI + ExistingObligations
\]

The applicant passes this part of the check only when:

\[
TotalMonthlyPayment \leq MaximumAllowed
\]

For example, if monthly income is `50,000`, the maximum allowed combined monthly payments are `20,000`. Existing obligations and the new EMI must fit within that limit.

### 3. Preliminary obligations check

Before asking for loan details, the program rejects an applicant when existing monthly obligations are already **equal to or greater than 40%** of monthly income. This avoids asking for loan details when there is no room under the program's payment limit for another EMI.

The final eligibility check is still performed after the EMI has been calculated.

## Interest-rate slabs

The `displayRateSlab()` function classifies the rate entered by the user:

| Slab | Annual interest rate |
|---|---:|
| Slab 1 | Up to 8.5% |
| Slab 2 | Above 8.5%, up to 10.0% |
| Slab 3 | Above 10.0%, up to 12.0% |
| Above standard slabs | Above 12.0% |

**Important:** These slabs only classify and display the entered rate. The program does not automatically change the interest rate based on the slab.

## Amortization schedule

For an eligible applicant, `displayAmortization()` prints up to the first 12 repayment instalments. Each row contains:

| Column | Meaning |
|---|---|
| `Month` | Repayment month number, including the months in the moratorium period |
| `EMI` | Monthly instalment |
| `Interest` | Interest charged on the outstanding balance for that month |
| `Principal` | Part of the EMI applied to reducing the loan balance |
| `Balance` | Remaining balance after the principal payment |

For each displayed repayment month, the calculation is:

```cpp
double interest = principal * r;
double principalPaid = emi - interest;
principal = principal - principalPaid;
```

The schedule also prevents the principal payment in a displayed row from being greater than the remaining balance.

The schedule is intentionally limited to the first 12 repayment months; it is not a complete loan statement.

## Input validation and exception handling

The program uses `cin` checks and `throw -1` to handle invalid input. For example:

```cpp
if (!(cin >> principal) || principal <= 0)
    throw -1;
```

This condition detects either a failed numeric input operation (such as entering text instead of a number) or a value that is not positive.

The matching `catch` block handles the thrown integer:

```cpp
catch (int error) {
    cout << "\nWrong Input! Please enter valid loan details.\n";
    if (cin.eof())
        return 0;
    cin.clear();
    cin.ignore(1000, '\n');
}
```

- `catch (int error)` catches the integer thrown by `throw -1`.
- `cin.clear()` resets the input stream's error state.
- `cin.ignore(1000, '\n')` discards the rest of the invalid input line.
- The surrounding `while (true)` loop then asks for the details again.
- If the input stream reaches end-of-file, the program exits instead of retrying indefinitely.

The code validates positive loan amounts, interest rates, durations, and monthly income. It also checks that the processing fee and existing obligations are not negative, that the moratorium is not negative, and that the moratorium is shorter than the total loan duration.

## Project structure

This project is a single-file console application:

```text
Loan-EMI-Calculator/
└── main.cpp
```

The source file contains:

| Component | Responsibility |
|---|---|
| `Applicant` structure | Stores the applicant's name, age, income, and existing obligations. |
| `EMICalculator` class | Provides the overloaded EMI calculation functions. |
| `LoanApplication` class | Checks eligibility, displays rate slabs, and generates the amortization schedule. |
| `main()` | Collects input, controls program flow, selects the EMI calculation, and displays results. |

## Requirements

- A C++ compiler with **C++11 or later** support.
- Standard C++ library headers: `<iostream>`, `<cmath>`, and `<string>`.
- A terminal or command prompt to run the compiled program.

No third-party libraries are required.

## Build and run

### Linux (GCC or Clang)

Save the source code as `main.cpp`, then run:

```bash
g++ -std=c++11 -O2 -Wall -Wextra main.cpp -o loan_emi
./loan_emi
```

Using Clang:

```bash
clang++ -std=c++11 -O2 -Wall -Wextra main.cpp -o loan_emi
./loan_emi
```

### Windows (MinGW-w64)

Open Command Prompt or PowerShell in the folder containing `main.cpp`:

```powershell
g++ -std=c++11 -O2 -Wall -Wextra main.cpp -o loan_emi.exe
.\loan_emi.exe
```

### Windows (Visual Studio)

Create a C++ Console App, put the supplied code in the main source file, build the project, and run it.

## Example input

The following is an example set of values to enter when running the program. It is illustrative; the program's approval decision depends on the calculated EMI and the eligibility rules described above.

```text
Applicant Name: Alex
Applicant Age: 30
Monthly Salary: 50000
Existing Monthly Obligations: 5000

Loan Amount: 1000000
Interest Rate: 9
Loan Duration (years): 5
Processing Fee: 10000
Moratorium Months: 3
```

The application will display the loan information and calculated EMI, identify the interest-rate slab, perform the final eligibility check, and print the first 12 repayment rows if the applicant is eligible.

## C++ concepts demonstrated

- **Structures:** grouping related applicant information in `Applicant`.
- **Classes and objects:** separating EMI calculations from loan-application checks.
- **Encapsulation:** keeping the eligibility ratio and rate-slab thresholds private inside `LoanApplication`.
- **Function overloading:** using multiple `calculateEMI()` functions with different parameter lists.
- **Exception handling:** using `throw` and `catch` to handle invalid input.
- **Input stream handling:** checking, clearing, and recovering `cin` after failed input.
- **Loops:** using `while` loops for input retries and a `for` loop for the amortization rows.
- **Conditional statements:** selecting the EMI calculation method and applying eligibility rules.
- **Mathematical functions:** using `pow()` from `<cmath>` for compound interest and EMI calculations.
- **Type conversion:** converting the loan duration in months to an integer for the amortization schedule.

## Current limitations

The following are limitations of the current implementation, rather than features that the program already supports:

1. **Single-word applicant names:** `cin >> applicant.name` stops at whitespace, so names containing spaces are not read in full.
2. **No currency formatting:** amounts are printed without a currency symbol or fixed two-decimal formatting. All monetary inputs should use the same currency unit.
3. **No zero-interest loans:** the program requires the interest rate to be greater than zero; the EMI formula would need a separate case for a 0% rate.
4. **Fractional loan durations:** `years` is a `double`, but the amortization schedule converts `years * 12` to an `int`. A fractional duration can therefore be truncated when the schedule's month count is created. Whole-year durations avoid that ambiguity in the current version.
5. **Partial amortization output:** only the first 12 repayment months are displayed, not the complete repayment schedule.
6. **No final totals:** the program does not calculate or display total interest, total repayment, or a final settlement figure.
7. **Fixed eligibility policy:** the age range, 40% payment limit, and rate slabs are hard-coded demonstration rules.
8. **No persistent records:** applicant and loan details are not saved to a file or database.
9. **Basic validation only:** the program checks input types and broad value limits, but it is not a complete real-world loan underwriting system.

## Possible improvements

- Read full applicant names with `getline()`.
- Format monetary values to two decimal places using `<iomanip>`.
- Handle a 0% interest rate separately.
- Require whole-number loan durations, or define and consistently support fractional-year durations.
- Print the complete amortization schedule and calculate total interest and total repayment.
- Add unit tests for standard EMI, fee, moratorium, combined fee/moratorium, and eligibility boundary cases.
- Move the hard-coded eligibility thresholds into a configuration section or accept them as inputs.
- Split the project into header and source files as it grows.
- Save application results to CSV or a database.

---

## License

No license has been specified for this project. Add a license file before distributing or reusing the project under particular licensing terms.
