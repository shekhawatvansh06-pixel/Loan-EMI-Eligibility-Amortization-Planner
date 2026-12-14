#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <string>
#include <limits>

using namespace std;

struct Applicant {
    string name;
    int age{};
    double monthlyIncome{};
    double existingObligations{};
};

struct Moratorium {
    int months{};
};

class EMICalculator {
private:
    // Illustrative policy values. Change these constants to match a bank's policy.
    const double MAX_EMI_TO_INCOME_RATIO = 0.50;
    const int MIN_AGE = 21;
    const int MAX_AGE = 60;

    static constexpr double RATE_SLAB_1_LIMIT = 300000.0;
    static constexpr double RATE_SLAB_2_LIMIT = 1000000.0;
    static constexpr double RATE_SLAB_1 = 10.0;
    static constexpr double RATE_SLAB_2 = 11.0;
    static constexpr double RATE_SLAB_3 = 12.0;

    static void validateLoanInputs(double principal, double annualRate, int years) {
        if (principal <= 0 || annualRate <= 0 || years <= 0)
            throw invalid_argument("Principal, interest rate and tenure must be greater than zero.");
        if (!isfinite(principal) || !isfinite(annualRate))
            throw invalid_argument("Loan values must be finite numbers.");
    }

    static double standardEMI(double principal, double annualRate, int months) {
        const double monthlyRate = annualRate / (12.0 * 100.0);
        if (monthlyRate == 0.0) return principal / months;

        const double factor = pow(1.0 + monthlyRate, months);
        return principal * monthlyRate * factor / (factor - 1.0);
    }

public:
    double getInterestRate(double principal) const {
        if (principal <= 0)
            throw invalid_argument("Loan amount must be greater than zero.");

        if (principal <= RATE_SLAB_1_LIMIT) return RATE_SLAB_1;
        if (principal <= RATE_SLAB_2_LIMIT) return RATE_SLAB_2;
        return RATE_SLAB_3;
    }

    // Overload 1: principal, annual interest rate and tenure.
    double calculateEMI(double principal, double annualRate, int years) const {
        validateLoanInputs(principal, annualRate, years);
        return standardEMI(principal, annualRate, years * 12);
    }

    // Overload 2: processing fee is capitalised into the financed amount.
    double calculateEMI(double principal, double annualRate, int years,
                        double processingFee) const {
        validateLoanInputs(principal, annualRate, years);
        if (processingFee < 0 || !isfinite(processingFee))
            throw invalid_argument("Processing fee cannot be negative or non-finite.");
        return standardEMI(principal + processingFee, annualRate, years * 12);
    }

    // Overload 3: interest during the moratorium is added to principal.
    // The moratorium months are part of the total tenure.
    double calculateEMI(double principal, double annualRate, int years,
                        Moratorium moratorium) const {
        validateLoanInputs(principal, annualRate, years);
        const int totalMonths = years * 12;
        if (moratorium.months < 0 || moratorium.months >= totalMonths)
            throw invalid_argument("Moratorium must be at least 0 and shorter than the total tenure.");

        const double monthlyRate = annualRate / (12.0 * 100.0);
        const double adjustedPrincipal =
            principal * pow(1.0 + monthlyRate, moratorium.months);
        const int repaymentMonths = totalMonths - moratorium.months;
        return standardEMI(adjustedPrincipal, annualRate, repaymentMonths);
    }

    bool isEligible(const Applicant& applicant, double proposedEMI,
                    string& reason) const {
        if (applicant.age < MIN_AGE || applicant.age > MAX_AGE) {
            reason = "Applicant age must be between " + to_string(MIN_AGE) +
                     " and " + to_string(MAX_AGE) + " years.";
            return false;
        }

        const double maximumTotalEMI =
            applicant.monthlyIncome * MAX_EMI_TO_INCOME_RATIO;
        const double availableEMI = maximumTotalEMI - applicant.existingObligations;

        if (availableEMI <= 0) {
            reason = "Existing obligations use the permitted EMI-to-income capacity.";
            return false;
        }
        if (proposedEMI > availableEMI) {
            reason = "Proposed EMI exceeds the available monthly repayment capacity.";
            return false;
        }

        reason = "Applicant meets the configured age and repayment-capacity checks.";
        return true;
    }

    void printAmortizationSchedule(double principal, double annualRate,
                                   double emi, int startMonth = 1) const {
        if (principal <= 0 || annualRate <= 0 || emi <= 0 || startMonth <= 0)
            throw invalid_argument("Schedule values must be greater than zero.");

        const double monthlyRate = annualRate / (12.0 * 100.0);
        double balance = principal;

        cout << "\nAMORTIZATION SCHEDULE (FIRST 12 REPAYMENT MONTHS)\n";
        cout << left << setw(9) << "Month"
             << right << setw(15) << "Opening"
             << setw(13) << "EMI"
             << setw(13) << "Interest"
             << setw(13) << "Principal"
             << setw(15) << "Closing" << '\n';
        cout << string(78, '-') << '\n';

        for (int i = 0; i < 12 && balance > 0.005; ++i) {
            const double interest = balance * monthlyRate;
            const double actualEMI = min(emi, balance + interest);
            const double principalPaid = actualEMI - interest;
            const double closing = max(0.0, balance - principalPaid);

            cout << left << setw(9) << (startMonth + i)
                 << right << fixed << setprecision(2)
                 << setw(15) << balance
                 << setw(13) << actualEMI
                 << setw(13) << interest
                 << setw(13) << principalPaid
                 << setw(15) << closing << '\n';

            balance = closing;
        }
    }
};

static double readPositiveDouble(const string& prompt) {
    double value;
    cout << prompt;
    if (!(cin >> value) || !isfinite(value) || value <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Enter a valid number greater than zero.");
    }
    return value;
}

static int readPositiveInt(const string& prompt) {
    int value;
    cout << prompt;
    if (!(cin >> value) || value <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Enter a whole number greater than zero.");
    }
    return value;
}

int main() {
    cout << "====================================================\n";
    cout << "       LOAN EMI ELIGIBILITY & AMORTIZATION PLANNER\n";
    cout << "====================================================\n";
    cout << "Author: Vansh Shekhawat | Roll No: 25EACCC042\n\n";

    try {
        Applicant applicant;
        cout << "Applicant name: ";
        getline(cin >> ws, applicant.name);
        if (applicant.name.empty())
            throw invalid_argument("Applicant name cannot be empty.");

        applicant.age = readPositiveInt("Age (years): ");
        applicant.monthlyIncome = readPositiveDouble("Monthly income (Rs.): ");

        cout << "Existing monthly loan obligations (Rs.; enter 0 if none): ";
        if (!(cin >> applicant.existingObligations) ||
            !isfinite(applicant.existingObligations) ||
            applicant.existingObligations < 0) {
            throw invalid_argument("Existing obligations must be zero or a positive number.");
        }

        const double principal = readPositiveDouble("Requested loan amount (Rs.): ");
        const int years = readPositiveInt("Loan tenure (years): ");

        EMICalculator calculator;
        const double annualRate = calculator.getInterestRate(principal);

        cout << "\nSelect EMI calculation mode:\n";
        cout << "1. Standard EMI\n";
        cout << "2. EMI with processing fee\n";
        cout << "3. EMI with moratorium period\n";
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice) || choice < 1 || choice > 3)
            throw invalid_argument("Choose 1, 2 or 3.");

        double emi = 0.0;
        double schedulePrincipal = principal;
        int scheduleStartMonth = 1;

        if (choice == 1) {
            emi = calculator.calculateEMI(principal, annualRate, years);
        } else if (choice == 2) {
            cout << "Processing fee (Rs.): ";
            double fee;
            if (!(cin >> fee) || !isfinite(fee) || fee < 0)
                throw invalid_argument("Processing fee must be zero or positive.");
            schedulePrincipal += fee;
            emi = calculator.calculateEMI(principal, annualRate, years, fee);
        } else {
            cout << "Moratorium period (months): ";
            int months;
            if (!(cin >> months) || months < 0)
                throw invalid_argument("Moratorium months cannot be negative.");
            if (months >= years * 12)
                throw invalid_argument("Moratorium must be shorter than the total loan tenure.");

            const double monthlyRate = annualRate / (12.0 * 100.0);
            schedulePrincipal = principal * pow(1.0 + monthlyRate, months);
            scheduleStartMonth = months + 1;
            emi = calculator.calculateEMI(principal, annualRate, years,
                                          Moratorium{months});
        }

        cout << fixed << setprecision(2);
        cout << "\n---------------- LOAN SUMMARY ----------------\n";
        cout << "Applicant          : " << applicant.name << '\n';
        cout << "Loan principal     : Rs. " << principal << '\n';
        cout << "Annual interest    : " << annualRate << "% (configured slab)\n";
        cout << "Tenure             : " << years << " years\n";
        cout << "Calculated EMI     : Rs. " << emi << " per month\n";
        cout << "Existing obligations: Rs. "
             << applicant.existingObligations << " per month\n";

        string reason;
        const bool eligible = calculator.isEligible(applicant, emi, reason);
        cout << "Eligibility        : " << (eligible ? "ELIGIBLE" : "NOT ELIGIBLE")
             << '\n';
        cout << "Decision details   : " << reason << '\n';

        if (eligible) {
            calculator.printAmortizationSchedule(
                schedulePrincipal, annualRate, emi, scheduleStartMonth);
        } else {
            cout << "\nSchedule not printed because the proposed loan did not pass "
                    "the configured eligibility checks.\n";
        }

        cout << "\nNote: This is an educational estimator, not a bank approval or "
                "a binding loan quotation.\n";
    } catch (const exception& ex) {
        cerr << "\nInput/processing error: " << ex.what() << '\n';
        cerr << "Please run the program again with valid values.\n";
        return 1;
    }

    return 0;
}
