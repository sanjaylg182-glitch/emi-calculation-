# P25 – Loan EMI Eligibility and Amortization Planner

## Project Overview

This is a console-based C++ loan EMI calculator. It calculates the monthly instalment (EMI), considers a processing fee and a moratorium period, performs preliminary and final applicant eligibility checks, and displays up to the first 12 repayment months in an amortization schedule.

## Libraries Used

The program uses only these three standard headers:

- `<iostream>` – console input and output.
- `<cmath>` – the `pow()` function used in EMI and moratorium calculations.
- `<string>` – stores the applicant's name.

No `<iomanip>` or other headers are used.

## Features

1. Calculates normal monthly EMI.
2. Calculates EMI after adding a processing fee to the financed amount.
3. Calculates EMI after adding interest accumulated during a moratorium.
4. Uses function overloading for the three EMI calculation cases.
5. Stores applicant details in an `Applicant` structure.
6. Validates input using `try`, `throw`, and `catch`.
7. Rejects applicants immediately if they do not meet the age rule.
8. Rejects applicants before asking for loan details if existing obligations are already 40% or more of monthly income.
9. Checks the final EMI plus existing obligations against 40% of monthly income.
10. Displays an interest-rate slab based on the entered rate.
11. Displays up to the first 12 repayment months in an amortization schedule.

## Program Flow

The program runs in this order:

1. **Create objects:** Create `EMICalculator` and `LoanApplication` objects and an `Applicant` structure variable.
2. **Collect applicant details:** Ask for the applicant's name, age, monthly income, and existing monthly obligations.
3. **Perform preliminary eligibility checks:**
   - If the age is below 21 or above 60, reject the application and end the program immediately. The program does not ask for salary, obligations, or loan details after an age rejection.
   - If existing monthly obligations are equal to or greater than 40% of monthly income, reject the application and end the program. The program does not ask for loan details.
4. **Collect loan details:** Only applicants who pass the preliminary checks are asked for the loan amount, interest rate, duration, processing fee, and moratorium.
5. **Calculate EMI:** Select the appropriate overloaded `calculateEMI()` function.
6. **Perform final eligibility check:** Add the new EMI to existing monthly obligations. If the total is greater than 40% of monthly income, reject the application and end the program.
7. **Display amortization:** Display the repayment schedule only when the applicant passes the final eligibility check.

Invalid input is handled by the relevant `catch` block. The program clears the failed input state and asks again for the details in that stage. If input ends unexpectedly, the program exits instead of repeatedly retrying.

## Input Details

### Applicant details

- Applicant name (one word).
- Applicant age.
- Monthly salary/income.
- Existing monthly loan obligations.

### Loan details

These are requested only after the applicant passes the preliminary eligibility checks:

- Loan amount.
- Annual interest rate in percent.
- Loan duration in years.
- Processing fee (`0` if none).
- Moratorium duration in months (`0` if none).

## Calculation Logic

### 1. Normal EMI

For principal `P`, monthly interest rate `r`, and number of monthly instalments `n`:

`EMI = P * r * (1 + r)^n / ((1 + r)^n - 1)`

The annual percentage rate is converted to a monthly decimal rate:

`r = annual rate / 1200`

The number of instalments is:

`n = loan duration in years * 12`

### 2. Processing Fee

The processing fee is added to the financed principal before calculating EMI:

`Financed amount = loan amount + processing fee`

### 3. Moratorium

Interest is compounded over the moratorium months:

`Adjusted principal = principal * (1 + r)^moratorium`

The repayment period is reduced by the moratorium duration:

`Remaining months = total months - moratorium months`

### 4. Eligibility

The project uses these simplified rules:

- Applicant age must be from 21 through 60.
- Existing monthly obligations must be less than 40% of monthly income before loan details are requested.
- After EMI is calculated, new EMI plus existing obligations must not exceed 40% of monthly income.

These are demonstration rules, not an actual bank's loan approval policy.

### 5. Amortization

For each displayed repayment month:

- Interest = opening balance × monthly interest rate.
- Principal repaid = EMI − interest.
- Closing balance = opening balance − principal repaid.

The schedule displays up to the first 12 repayment months. If fewer than 12 repayment months remain, it displays only the remaining months.

## OOP Concepts Demonstrated

- **Class and objects:** `EMICalculator` and `LoanApplication`.
- **Function overloading:** Three `calculateEMI()` functions use different parameter lists.
- **Structure:** `Applicant` groups applicant information.
- **Constant data members:** Maximum EMI ratio and interest-rate thresholds are constant members.
- **Encapsulation:** Loan calculation and eligibility operations are grouped into classes.
- **Exception handling:** Invalid input is handled using `try`, `throw`, and `catch`.

##
## Notes and Limitations

- The applicant name is read as one word because the program uses `cin >> applicant.name`.
- The interest-rate slabs only classify the entered interest rate; they do not change it.
- The eligibility rules are simplified for an academic project.
- The amortization schedule is limited to the first 12 repayment months.
- Output is not formatted to fixed decimal places because `<iomanip>` is not included.
- The program requires a positive interest rate; zero-interest loans are not accepted by the input validation.
