#include <iostream>
#include <random>
#include <limits>
#include <string>

using std::cin;
using std::cout;
using std::endl;
using std::string;


int get_valid_int(const string &prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            return x;
        } else {
            cout << "Please enter a valid integer.\n";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main() {
    std::random_device rd;
    std::mt19937_64 rng(rd());

    cout << "=== Number Guessing Game ===\n\n";

    bool play_again = true;
    while (play_again) {
        cout << "Choose difficulty:\n"
             << "  1) Easy   (1-20, 8 attempts)\n"
             << "  2) Medium (1-100, 10 attempts)\n"
             << "  3) Hard   (1-500, 12 attempts)\n             "
             << "Enter 1, 2 or 3: ";

        int diff;
        while (!(cin >> diff) || (diff < 1 || diff > 3)) {
            cout << "Invalid choice. Enter 1, 2 or 3: ";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        int low = 1, high = 20, maxAttempts = 8;
        if (diff == 2) { high = 100; maxAttempts = 10; }
        else if (diff == 3) { high = 500; maxAttempts = 12; }

        std::uniform_int_distribution<int> dist(low, high);
        int secret = dist(rng);

        cout << "\nI've chosen a number between " << low << " and " << high << ".\n";
        cout << "You have " << maxAttempts << " attempts. Good luck!\n\n";

        bool won = false;
        int attemptsUsed = 0;

        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        while (attemptsUsed < maxAttempts && !won) {
            int guess = get_valid_int("Enter your guess: ");
            attemptsUsed++;

            if (guess == secret) {
                won = true;
                break;
            }

            if (guess < secret) {
                cout << "Too low.";
            } else {
                cout << "Too high.";
            }

            int remaining = maxAttempts - attemptsUsed;
            if (attemptsUsed % 3 == 0 || remaining == 0) {
                int diffAbs = std::abs(secret - guess);
                if (diffAbs <= (high - low) / 20) cout << " You're very close!";
                else if (diffAbs <= (high - low) / 6) cout << " You're close.";
                else if (diffAbs <= (high - low) / 3) cout << " Not too far.";
                else cout << " You're far away.";
            }

            cout << " Attempts left: " << remaining << "\n";
        }

        if (won) {
            cout << "\n🎉 Correct! You guessed the number " << secret
                 << " in " << attemptsUsed << (attemptsUsed==1?" attempt.\n":" attempts.\n");

            int score = std::max(0, (maxAttempts - attemptsUsed + 1) * 10);
            cout << "Score: " << score << "\n";
        } else {
            cout << "\nSorry — out of attempts. The number was " << secret << ".\n";
        }

        cout << "\nDo you want to play again? (y/n): ";
        char c;
        while (true) {
            if (cin >> c) {
                if (c == 'y' || c == 'Y') { play_again = true; break; }
                if (c == 'n' || c == 'N') { play_again = false; break; }
            }
            cout << "Please type 'y' or 'n': ";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        cout << "\n";
    }

    cout << "Thanks for playing! Goodbye.\n";
    return 0;
}
