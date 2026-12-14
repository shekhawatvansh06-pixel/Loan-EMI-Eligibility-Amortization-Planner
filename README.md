# Loan EMI Eligibility & Amortization Planner

**Project ID:** P25  
**Author:** Vansh Shekhawat  
**Roll Number:** 25EACCC042  
**Category:** Banking Applications  
**Language:** C++ (C++17)

## 1. Project overview

The Loan EMI Eligibility & Amortization Planner is a console-based C++ application. It estimates a monthly loan instalment (EMI), checks repayment eligibility using applicant income, age and existing monthly obligations, and displays the first 12 repayment entries in an amortization schedule.

The project demonstrates function overloading, classes and objects, a structure, constant policy values, mathematical calculations, formatted console output and exception handling.

## 2. Features

- Three overloaded `calculateEMI()` functions:
  1. Standard EMI using principal, annual interest rate and tenure.
  2. EMI with a processing fee capitalised into the financed amount.
  3. EMI with a moratorium period; interest accrues during the moratorium and is added to the balance.
- Interest-rate slabs are stored as constants.
- Eligibility checks use applicant age, monthly income and existing obligations.
- Prints the first 12 repayment months with opening balance, EMI, interest, principal repaid and closing balance.
- Rejects invalid, negative, zero or non-finite loan inputs using exceptions and validation.
- Uses `<cmath>`, `<iomanip>`, `<iostream>`, `<limits>`, `<stdexcept>` and `<string>`.

## 3. Project structure

```text
P25_Loan_EMI_Planner/
├── main.cpp
└── README.md
```

## 4. Requirements

- A C++ compiler supporting C++17 (GCC, MinGW-w64, Clang or MSVC).
- Windows, Linux or macOS terminal / command prompt.

No third-party libraries are required.

## 5. Compile and run

### Windows (MinGW / g++)

Open a terminal in the project folder:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o LoanEMIPlanner.exe
LoanEMIPlanner.exe
```

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o LoanEMIPlanner
./LoanEMIPlanner
```

### Visual Studio Code

1. Open the project folder in VS Code.
2. Open `main.cpp`.
3. Open Terminal → New Terminal.
4. Run the compile command for your operating system.
5. Run the generated executable.

Make sure the C++ compiler is installed and available in the system `PATH`.

## 6. How the calculations work

For principal `P`, monthly interest rate `r` (annual rate divided by 12 and by 100), and number of monthly instalments `n`:

```text
EMI = P × r × (1 + r)^n / ((1 + r)^n - 1)
```

- **Processing-fee overload:** the fee is added to the amount being financed before calculating EMI.
- **Moratorium overload:** monthly interest is compounded into the outstanding balance for the moratorium months. The remaining months are used for EMI repayment. The moratorium is included within the total tenure.
- **Eligibility:** proposed EMI plus existing monthly obligations must not exceed the configured maximum share of monthly income. The configured age range must also be met.

## 7. Configurable policy assumptions

The following values are illustrative defaults in `EMICalculator`. They are not claimed to be the policy of any real bank.

| Setting | Default |
|---|---:|
| Maximum EMI-to-income ratio | 50% |
| Minimum applicant age | 21 years |
| Maximum applicant age | 60 years |
| Loan up to Rs. 3,00,000 | 10% p.a. |
| Above Rs. 3,00,000 up to Rs. 10,00,000 | 11% p.a. |
| Above Rs. 10,00,000 | 12% p.a. |

Edit the constants in `EMICalculator` to experiment with other assumptions.

## 8. Main program components

| Component | Responsibility |
|---|---|
| `Applicant` structure | Stores name, age, monthly income and existing obligations |
| `EMICalculator` class | Holds policy constants and EMI / eligibility / schedule methods |
| `calculateEMI()` overload 1 | Calculates standard EMI |
| `calculateEMI()` overload 2 | Calculates EMI including financed processing fee |
| `calculateEMI()` overload 3 | Calculates EMI after a moratorium |
| `printAmortizationSchedule()` | Prints up to the first 12 repayment months |
| Input helper functions | Validate numeric console input |

## 9. Example test scenarios

Use these as manual test ideas:

- Standard EMI: enter valid applicant details, choose mode `1`.
- Processing fee: choose mode `2` and enter a non-negative fee.
- Moratorium: choose mode `3` and enter a moratorium shorter than the total tenure.
- Age rejection: enter an age outside the configured range.
- Repayment-capacity rejection: enter existing obligations that leave insufficient EMI capacity.
- Invalid input: enter zero or a negative principal, income or tenure and confirm that the program reports an error.

## 10. Limitations and future improvements

- The current program uses illustrative interest slabs and a simplified eligibility rule.
- It does not connect to a bank, credit bureau or live interest-rate service.
- Taxes, insurance, late fees, floating-rate changes and bank-specific rules are not modelled.
- A future version could add a file/database for storing applications, CSV/PDF schedule export, a graphical interface, and configurable bank profiles.

## 11. Disclaimer

This project is an educational programming demonstration. Its output is an estimate only and must not be treated as a bank's loan sanction, financial advice or a binding quotation.
