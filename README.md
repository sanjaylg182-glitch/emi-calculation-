# Loan EMI Calculator and Eligibility Planner

A console-based C++ project that calculates a loan's monthly EMI, checks a basic applicant-eligibility rule, classifies the entered interest rate into a rate slab, and displays the first 12 months of the repayment amortization schedule.

## Features

- Calculates EMI using three overloaded `calculateEMI()` functions:
  - Basic EMI calculation.
  - EMI calculation with a processing fee added to the financed amount.
  - EMI calculation after adding interest accrued during a moratorium period.
- Stores applicant information in an `Applicant` structure.
- Performs basic input validation using `try`, `throw`, and `catch`.
- Checks the applicant against the project's illustrative age and EMI-to-income rules.
- Classifies the entered interest rate into one of three configured rate slabs, or as above the configured slabs.
- Prints the loan details and the first 12 repayment rows in an aligned amortization table.
- Uses `iomanip` to format monetary values to two decimal places and align table columns.

## Requirements

- A C++ compiler that supports C++11 or later.
- Standard C++ library (no external libraries are required).

## Inputs

The program requests:

| Input | Meaning | Validation in the program |
|---|---|---|
| Applicant name | Applicant's name | Read as one word (`cin >> name`) |
| Age | Applicant's age in years | Must be a positive number; eligibility rule then accepts ages 21 through 60 |
| Monthly salary | Applicant's monthly income | Must be greater than zero |
| Existing monthly obligations | Existing monthly loan/repayment commitments | Must be zero or greater |
| Loan amount | Principal requested | Must be greater than zero |
| Interest rate | Annual interest rate in percent | Must be greater than zero |
| Loan duration | Duration in years | Must be greater than zero |
| Processing fee | Fee added to the amount being financed | Must be zero or greater |
| Moratorium | Months before EMI repayment begins | Must be zero or greater and less than the total loan months |

If a numeric input is invalid, the program clears the failed input state, discards the rest of that input line, displays an error, and restarts the input sequence.

## EMI calculation

The annual percentage rate is converted into a monthly decimal rate:

```text
monthly rate = annual rate / 1200
number of months = loan duration in years * 12
```

For a positive monthly rate, the EMI formula used is:

```text
EMI = P * r * (1 + r)^n / ((1 + r)^n - 1)
```

Where:

- `P` is the amount being financed.
- `r` is the monthly interest rate.
- `n` is the number of repayment months.

A processing fee is added to `P`. For a moratorium, interest is compounded onto the principal for the moratorium months, and the EMI is calculated over the months remaining after the moratorium.

## Eligibility rules used in this project

The `LoanApplication` class applies two simple rules:

1. Applicant age must be from 21 through 60, inclusive.
2. New EMI plus existing monthly obligations must not exceed 40% of monthly income.

In formula form:

```text
EMI + existing monthly obligations <= monthly income * 0.40
```

These are demonstration rules coded for this project, not a real lender's underwriting policy or a guarantee of loan approval.

## Interest-rate slabs

The `LoanApplication` class uses these constant thresholds to label the entered rate:

- Slab 1: rate up to 8.5%.
- Slab 2: above 8.5% and up to 10.0%.
- Slab 3: above 10.0% and up to 12.0%.
- Above standard slabs: greater than 12.0%.

The slab display only classifies the rate entered by the user. It does not change the rate used in the EMI calculation.

## Amortization schedule

When the applicant passes the eligibility checks, the program prints an amortization table for the first 12 repayment rows. Each row shows:

- Month number (counted after the moratorium period).
- EMI.
- Interest portion of that EMI.
- Principal portion of that EMI.
- Remaining balance after the payment.

The monthly interest is calculated on the current balance. The principal repaid is `EMI - interest`.

## Program flow

1. Create the EMI calculator and loan application objects.
2. Read applicant and loan information, validating numeric entries.
3. Select the appropriate overloaded EMI function based on the processing fee and moratorium values.
4. Display the loan details and calculated EMI.
5. Display the interest-rate slab.
6. Check age and monthly repayment affordability.
7. If eligible, display the amortization schedule; otherwise, skip the schedule.

## OOP and C++ concepts demonstrated

| Concept | Where it appears |
|---|---|
| Class and object | `EMICalculator`, `LoanApplication`, and their objects in `main()` |
| Function overloading | Three `calculateEMI()` functions with different parameter lists |
| Structure | `Applicant` stores related applicant data |
| Encapsulation | Eligibility, rate-slab, and amortization operations are grouped in `LoanApplication` |
| Constant data members | `MAX_EMI_RATIO` and the interest-rate slab thresholds |
| Exception handling | `try`, `throw`, and `catch` validate input failures |
| Formatted I/O | `fixed`, `setprecision`, `setw`, and `left` from `<iomanip>` |

## Important assumptions and limitations

- This is an educational calculator, not a real bank approval system.
- The program reads the applicant name as one word; names containing spaces are not captured in full.
- The rate slabs only display a category; they do not select or modify the interest rate.
- The current amortization function prints 12 rows whenever eligibility passes. For a repayment period shorter than 12 months, it should be adjusted to print only the remaining number of repayment months.
- The amortization table is a simplified estimate. Actual lenders may use different fee treatment, moratorium rules, rounding, payment dates, and repayment conventions.
- The program does not perform credit-score checks, document verification, or lender-specific affordability checks.
