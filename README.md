# Loan EMI Eligibility and Amortization Planner (P25)

## Project Overview

This is a menu-free, console-based C++ loan EMI calculator. It calculates the monthly loan instalment (EMI), considers a processing fee and a moratorium period, checks basic applicant eligibility, and displays the first 12 repayment months in an amortization schedule.

## Libraries Used

The program uses only these standard headers:

- `<iostream>` — console input and output.
- `<cmath>` — the `pow()` function used in EMI and moratorium calculations.
- `<string>` — stores the applicant's name.

No `<iomanip>` or other headers are used.

## Features

1. Calculates normal monthly EMI.
2. Calculates EMI after adding a processing fee to the financed amount.
3. Calculates EMI after adding interest accumulated during a moratorium.
4. Uses function overloading for the three EMI calculation cases.
5. Stores applicant information in an `Applicant` structure.
6. Validates input using `try`, `throw`, and `catch`.
7. Checks applicant age against the project's 21–60 age range.
8. Checks whether the new EMI plus existing monthly obligations is no more than 40% of monthly income.
9. Displays an interest-rate slab based on the entered rate.
10. Displays up to the first 12 repayment months in an amortization schedule.

## OOP Concepts Demonstrated

- **Class and objects:** `EMICalculator` and `LoanApplication`.
- **Function overloading:** Three `calculateEMI()` functions use different parameter lists.
- **Structure:** `Applicant` groups the applicant's details.
- **Constant data members:** Eligibility ratio and rate-slab thresholds are constant.
- **Encapsulation:** Loan-related operations and rules are grouped inside classes.
- **Exception handling:** Invalid input causes an exception to be thrown and caught.

## Input Details

The program asks for:

- Applicant name (one word).
- Applicant age.
- Monthly salary/income.
- Existing monthly loan obligations.
- Loan amount.
- Annual interest rate (percentage).
- Loan duration in years.
- Processing fee (enter `0` if none).
- Moratorium duration in months (enter `0` if none).

## Calculation Logic

### 1. Normal EMI

For principal `P`, monthly interest rate `r`, and number of monthly instalments `n`:

`EMI = P * r * (1 + r)^n / ((1 + r)^n - 1)`

The annual percentage rate is converted to a monthly decimal rate using:

`r = annual rate / 1200`

The number of instalments is:

`n = loan duration in years * 12`

### 2. Processing Fee

The processing fee is added to the principal before calculating EMI:

`Financed amount = loan amount + processing fee`

### 3. Moratorium

Interest is compounded over the moratorium months:

`Adjusted principal = principal * (1 + r)^moratorium`

The EMI is then calculated over the remaining months:

`Remaining months = total months - moratorium months`

### 4. Eligibility

The project applies these checks:

- Applicant age must be from 21 through 60.
- New EMI plus existing monthly obligations must not exceed 40% of monthly income.

These are simplified project rules, not a real bank's loan approval criteria.

### 5. Amortization

For each displayed repayment month:

- Interest = opening balance × monthly interest rate.
- Principal repaid = EMI − interest.
- Closing balance = opening balance − principal repaid.

The program displays up to 12 repayment months. If fewer than 12 repayment months remain, it displays only the remaining months.

## Compile and Run

On Linux with g++:

```bash
g++ main.cpp -o emi_calculator
./emi_calculator
```

To specify the C++ standard:

```bash
g++ -std=c++11 main.cpp -o emi_calculator
./emi_calculator
```

## Notes and Limitations

- The applicant name is read as one word because the program uses `cin >> applicant.name`.
- The interest-rate slabs only classify the entered rate; they do not change it.
- The eligibility check is a simplified demonstration.
- The amortization table is limited to the first 12 repayment months.
- Output is printed without fixed decimal formatting because `<iomanip>` is intentionally not included.
- The program expects a positive interest rate; a zero-interest loan is not accepted by the input validation.

## Project File

`main.cpp` — complete source code.
