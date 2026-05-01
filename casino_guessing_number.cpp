#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits> // for input validation

class CasinoGame {
private:
    std::string playerName;
    double balance;
    int bettingAmount;
    int guess;
    int dice;

public:
    CasinoGame() {
        srand(time(0));

        std::cout << "\n===============================";
        std::cout << "\n   CASINO NUMBER GUESSING GAME";
        std::cout << "\n===============================\n";

        std::cout << "\nEnter Your Name: ";
        std::getline(std::cin, playerName);

        std::cout << "Enter Deposit amount to play game: $";
        while (!(std::cin >> balance) || balance <= 0) {
            std::cout << "Invalid amount! Enter again: $";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    void playRound() {
        // clear screen (cross-platform)
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        displayRules();

        std::cout << "\n\nYour current balance is $ " << balance << "\n";

        // Betting amount validation
        do {
            std::cout << playerName << ", enter amount to bet: $";
            while (!(std::cin >> bettingAmount) || bettingAmount <= 0) {
                std::cout << "Invalid amount! Enter again: $";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            if (bettingAmount > balance)
                std::cout << "Betting amount can't exceed balance!\n";

        } while (bettingAmount > balance);

        // Guess validation
        do {
            std::cout << "Guess number between 1 & 10: ";
            while (!(std::cin >> guess)) {
                std::cout << "Invalid input! Enter a number: ";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            if (guess < 1 || guess > 10)
                std::cout << "Number must be between 1 and 10!\n";

        } while (guess < 1 || guess > 10);

        // Generate number
        dice = rand() % 10 + 1;

        // Result
        if (dice == guess) {
            std::cout << "\n🎉 You won $" << bettingAmount * 10 << "!";
            balance += bettingAmount * 10;
        } else {
            std::cout << "\n❌ You lost $" << bettingAmount;
            std::cout << "\nWinning number was: " << dice;
            balance -= bettingAmount;
        }

        std::cout << "\nBalance: $" << balance << "\n";
    }

    bool canPlay() {
        if (balance <= 0) {
            std::cout << "\nYou are out of money. Game over!\n";
            return false;
        }
        return true;
    }

    void displayRules() {
        std::cout << "\n--- GAME RULES ---\n";
        std::cout << "1. Choose number between 1 to 10\n";
        std::cout << "2. Win = 10x bet\n";
        std::cout << "3. Lose = lose bet amount\n";
    }
};

int main() {
    CasinoGame game;
    char choice;

    do {
        if (!game.canPlay()) break;

        game.playRound();

        std::cout << "\nDo you want to play again? (y/n): ";
        std::cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    std::cout << "\nThanks for playing!\n";
    return 0;
}