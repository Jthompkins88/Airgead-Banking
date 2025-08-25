// airgead_banking.cpp


#include <iomanip>   
#include <iostream>   
#include <limits>     
#include <string>     


class InvestmentAccount {
public:

    InvestmentAccount(double t_initialInvestment,
                      double t_monthlyDeposit,
                      double t_annualInterest,
                      int t_numYears)
        : m_initialInvestment(t_initialInvestment),
          m_monthlyDeposit(t_monthlyDeposit),
          m_annualInterest(t_annualInterest),
          m_numYears(t_numYears) {}


    void displayReportNoDeposits() const {
        std::cout << "\n      Balance and Interest Without Additional Monthly Deposits\n";
        std::cout << "  ---------------------------------------------------------------\n";
        std::cout << "  Year       Year End Balance      Year End Earned Interest\n";
        std::cout << "  ---------------------------------------------------------------\n";

        double yearEndBalance = m_initialInvestment;
        for (int year = 1; year <= m_numYears; ++year) {
            // Calculate interest for the year based on current balance
            double interestEarned = yearEndBalance * (m_annualInterest / 100.0);
            // Update balance by adding the interest
            yearEndBalance += interestEarned;
            // Print formatted output for the year
            std::cout << std::setw(4) << year << std::setw(18) << std::fixed
                      << std::setprecision(2) << yearEndBalance << std::setw(26)
                      << interestEarned << '\n';
        }
    }

    /**
     * @brief Display year‑end balances and earned interest with monthly deposits.
     *
     * Interest is compounded monthly. Each month, the deposit is added, then
     * interest is calculated on the new balance: interest = balance × (rate/12).
     */
    void displayReportWithDeposits() const {
        std::cout << "\n       Balance and Interest With Additional Monthly Deposits\n";
        std::cout << "  ---------------------------------------------------------------\n";
        std::cout << "  Year       Year End Balance      Year End Earned Interest\n";
        std::cout << "  ---------------------------------------------------------------\n";

        double yearEndBalance = m_initialInvestment;
        for (int year = 1; year <= m_numYears; ++year) {
            double interestEarned = 0.0;
            // Loop through 12 months to compound monthly
            for (int month = 1; month <= 12; ++month) {
                // Add monthly deposit before computing interest
                yearEndBalance += m_monthlyDeposit;
                // Compute monthly interest
                double monthlyInterest = yearEndBalance * ((m_annualInterest / 100.0) / 12.0);
                // Add the monthly interest to the balance
                yearEndBalance += monthlyInterest;
                // Accumulate yearly interest for reporting
                interestEarned += monthlyInterest;
            }
            // Print formatted output for the year
            std::cout << std::setw(4) << year << std::setw(18) << std::fixed
                      << std::setprecision(2) << yearEndBalance << std::setw(26)
                      << interestEarned << '\n';
        }
    }

private:
    double m_initialInvestment; ///< Initial principal amount
    double m_monthlyDeposit;    ///< Monthly contribution amount
    double m_annualInterest;    ///< Annual interest rate (percentage)
    int    m_numYears;         ///< Number of years to invest
};


double getPositiveDouble(const std::string &t_prompt) {
    double value = 0.0;
    while (true) {
        std::cout << t_prompt;
        std::cin >> value;
        if (std::cin.fail() || value <= 0.0) {
            // Clear the error and ignore invalid input
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a positive number.\n";
        } else {
            // Valid input
            return value;
        }
    }
}


int getPositiveInt(const std::string &t_prompt) {
    int value = 0;
    while (true) {
        std::cout << t_prompt;
        std::cin >> value;
        if (std::cin.fail() || value <= 0) {
            // Clear the error and ignore invalid input
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a positive integer.\n";
        } else {
            // Valid input
            return value;
        }
    }
}

int main() {
    std::cout << "**************************************" << '\n';
    std::cout << "********** Airgead Banking **********" << '\n';
    std::cout << "**************************************" << '\n';

    bool keepRunning = true;
    while (keepRunning) {
        // Gather user input with validation
        double initialInvestment = getPositiveDouble("Enter Initial Investment Amount: ");
        double monthlyDeposit    = getPositiveDouble("Enter Monthly Deposit: ");
        double annualInterest    = getPositiveDouble("Enter Annual Interest (in %): ");
        int    numYears          = getPositiveInt("Enter Number of Years: ");

        // Prompt user to continue
        std::cout << "\nPress enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // consume leftover newline
        std::cin.get();

        // Create an InvestmentAccount object with the provided values
        InvestmentAccount account(initialInvestment, monthlyDeposit, annualInterest, numYears);

        // Display reports
        account.displayReportNoDeposits();
        account.displayReportWithDeposits();

        // Ask the user if they want to try different values
        std::cout << "\nWould you like to perform another calculation? (Y/N): ";
        char choice = 'N';
        std::cin >> choice;
        if (choice != 'Y' && choice != 'y') {
            keepRunning = false;
        }
        // Clear input buffer before next iteration
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\nThank you for using Airgead Banking's Investment Calculator. Goodbye!\n";
    return 0;
}