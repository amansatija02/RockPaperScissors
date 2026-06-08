#include <bits/stdc++.h>
using namespace std;

class GameStats {
private:
    int wins;
    int losses;
    int ties;
    int rounds;

    void printSeparator(char ch = '-', int width = 44) {
        cout << string(width, ch) << "\n";
    }

public:
    GameStats() {
        wins   = 0;
        losses = 0;
        ties   = 0;
        rounds = 0;
    }
    void addWin(){ 
        wins++;
        rounds++;
    }
    void addLoss(){ 
        losses++; 
        rounds++; 
    }
    void addTie(){ 
        ties++;   
        rounds++; 
    }

    int getWins(){
        return wins;
    }
    int getLosses(){
        return losses;
    }
    int getTies(){
        return ties;
    }
    int getRounds(){
        return rounds;
    }

    void displayScoreboard(){
        cout << "\n";
        printSeparator('=');
        cout << "              SCOREBOARD\n";
        printSeparator('=');
        cout << "  Rounds Played : " << rounds << "\n";
        cout << "  Your Wins     : " << wins   << "\n";
        cout << "  Bot Wins      : " << losses << "\n";
        cout << "  Ties          : " << ties   << "\n";
        printSeparator('=');
    }

    void displayFinalVerdict(){
        cout << "\n";
        printSeparator('=');
        cout << "\t\tFINAL RESULT\n";
        printSeparator('=');
        if (wins > losses) cout << "  Congratulations! YOU WIN the match!\n";
        else if (losses > wins) cout << "  Bot wins the match. Better luck next time!\n";
        else cout << "  The match ends in a TIE!\n";
        printSeparator('=');
        cout << "\n";
    }
};

class BaseGame {
protected:
    void printSeparator(char ch = '-', int width = 44){
        cout << string(width, ch) << "\n";
    }

    void printHeader(string title){
        printSeparator('=');
        cout << setw(32) << title << "\n";
        printSeparator('=');
        cout << "\n";
    }

public:
    virtual void run() = 0;
    virtual ~BaseGame(){}
};

class RPSGame : public BaseGame {
private:
    GameStats stats;
    int totalRounds;
    int streak;

    string toLower(string s) {
        for (char &c : s) c = tolower(c);
        return s;
    }

    string getBotChoice() {
        vector<string> moves = { "rock", "paper", "scissors" };
        int idx = rand() % 3;
        return moves[idx];
    }

    string getUserChoice() {
        string choice;
        while (true) {
            cout << "  Your move [rock / paper / scissors] : ";
            cin >> choice;
            choice = toLower(choice);
            if (choice == "rock" || choice == "paper" || choice == "scissors") return choice;
            cout << " Invalid input. Please enter rock, paper, or scissors.\n\n";
        }
    }

    string resolveRound(string &user, string &bot) {
        if (user == bot) return "tie";
        if ((user == "rock" && bot == "scissors") || (user == "scissors" && bot == "paper") || (user == "paper" && bot == "rock")){
            return "win";
        }
        return "loss";
    }

    void printRoundResult(string &user, string &bot, string &result, int roundNum) {
        cout << "\n";
        printSeparator();
        cout << "  Round  : " << roundNum << "\n";
        cout << "  You    : " << user << "\n";
        cout << "  Bot    : " << bot  << "\n";
        printSeparator();
        if (result == "win")  cout << "  >> Congratulations! You WIN this round!\n";
        else if (result == "loss") cout << "  >> Oops! Bot wins this round.\n";
        else cout << "  >> It's a TIE.\n";
        printSeparator();
        cout << "\n";
    }

    void printWinStreak() {
        if (streak == 3) cout << " You're on a 3-round win streak! Keep it up!\n\n";
        else if (streak == 5) cout << " Incredible! 5 wins in a row!\n\n";
        else if (streak > 5) cout << " Unstoppable! " << streak << " wins in a row!\n\n";
    }

    int getRoundCount() {
        int n;
        while (true) {
            cout << "Best of how many rounds? : ";
            cin >> n;
            if (cin.fail()) { 
                cin.clear();
                string dummy;
                cin >> dummy;
                cout << "Please enter a positive integer.\n\n";
            } 
            else if (n > 0) {
                return n;
            }
            else { 
                cout << "Please enter a positive integer.\n\n";
            }
        }
    }

    void resetMatch() {
        stats  = GameStats();
        streak = 0;
    }

    void playMatch() {
        resetMatch();
        totalRounds = getRoundCount();
        cout << "\n";

        for (int r = 1; r <= totalRounds; r++) {
            cout << "  --- Round " << r << " of " << totalRounds << " ---\n";

            string userMove = getUserChoice();
            string botMove  = getBotChoice();
            string result   = resolveRound(userMove, botMove);

            if (result == "win") {
                stats.addWin();
                streak++;
            } 
            else if (result == "loss") {
                stats.addLoss();
                streak = 0;
            } 
            else {
                stats.addTie();
            }

            printRoundResult(userMove, botMove, result, r);
            printWinStreak();
            stats.displayScoreboard();
        }

        stats.displayFinalVerdict();
    }

public:
    RPSGame() {
        totalRounds = 0;
        streak      = 0;
    }

    void run() {
        srand((unsigned int)time(0));
        printHeader("  ROCK  PAPER  SCISSORS");

        while (true) {
            playMatch();

            char ch;
            cout << "  Play another match? [y/n] : ";
            cin >> ch;
            while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N') {
                cout << "  Invalid input. Please enter 'y' or 'n': ";
                cin >> ch;
            }
            if (tolower(ch) != 'y') break;
            cout << "\n";
        }

        cout << "\n  Thanks for playing. Goodbye!\n\n";
    }
};

int main() {
    BaseGame* game = new RPSGame();
    game->run();
    delete game;
}