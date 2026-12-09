
# P25 – Loan EMI Calculator

## Description

The Loan EMI Calculator is a simple C++ console-based project that calculates the monthly Equated Monthly Installment (EMI) of a loan.

It supports basic EMI calculation, processing fees, and moratorium periods.

## Features

- Calculates monthly EMI.
- Supports processing fees.
- Supports moratorium periods.
- Uses function overloading.
- Validates user input.
- Uses exception handling with try, throw, and catch.

## OOP Concepts Used

1. **Class:** EMICalculator class.
2. **Object:** An object of EMICalculator is created in main().
3. **Function Overloading:** Three calculateEMI() functions with different parameters.
4. **Exception Handling:** try, throw, and catch are used for input validation.

## Header Files

- `<iostream>` – For input and output.
- `<cmath>` – For the pow() mathematical function.

## Input Details

| Input | Data Type | Validation |
|---|---|---|
| Loan Amount | double | Must be greater than 0 |
| Interest Rate | double | Must be greater than 0 |
| Loan Duration | double | Must be greater than 0 |
| Processing Fee | double | Must be 0 or greater |
| Moratorium | int | Must be 0 or greater and less than total loan months |

Enter `0` for processing fee or moratorium if you do not want to include that option.

## EMI Formula

EMI is calculated using:

EMI = [P × r × (1 + r)^n] / [(1 + r)^n - 1]

Where:

- P = Principal loan amount
- r = Monthly interest rate (Annual rate / 1200)
- n = Total number of monthly installments

## Moratorium Calculation

During the moratorium period, interest is added to the principal amount.

The remaining loan duration is then used to calculate the EMI.

## Function Overloading

The project contains three overloaded functions:

1. `calculateEMI(double principal, double rate, double years)`
   - Calculates basic EMI.

2. `calculateEMI(double principal, double rate, double years, double fee)`
   - Adds the processing fee to the principal before calculating EMI.

3. `calculateEMI(double principal, double rate, double years, int moratorium)`
   - Adds interest during the moratorium period and calculates EMI for the remaining duration.

## Project Structure

```text
P25-Loan-EMI-Calculator/
│
├── main.cpp
└── README.md
```

## Limitations

- This is an educational C++ project.
- It does not connect to any bank.
- Actual bank charges and loan conditions may differ.
- Moratorium interest is added to the principal amount.
