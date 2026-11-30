/* 
 
File:   main.cpp
Author: Fraser Barrett.
Created on June 12, 2026, 8:59 PM
Revised: November 29, 2026
 * Purpose: Blackjack game utilizing STL containers,
 *          iterators, algorithms, and object-oriented design.
 * 
 */

//System Libraries
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <cstring>
#include <fstream>
#include <string>
#include <queue>
#include "Deck.h"
#include "Dealer.h"
#include "HumanPlayer.h"
#include "BadBet.h"
#include "ScoreBoard.h"
using namespace std;

//Function prototypes
void rules();
void playGame(Deck &, ScoreBoard &, string, int);
void saveGame(string, int);
bool loadGame(string &, int &);
void showHand(Player &, string);

//Execution Begins here
int main(int argc, char** argv) {
    //Variable Declarations

    //Player name
    string name;

    //ScoreBoard object
    ScoreBoard board;

    //Load scores
    board.load();

    //Deck object
    Deck deck;  

    //Shuffle deck
    deck.shuffle();

    int choice;
    
    do {
        cout << "-------------Blackjack-------------" << endl;
        cout << "1. Play" << endl;
        cout << "2. Load" << endl;
        cout << "3. Rules" << endl;
        cout << "4. High Scores" << endl;
        cout << "5. Quit" << endl;
        cout << "Choice: ";
        while(!(cin>> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number: ";
        }

        switch(choice) {
            case 1: {
                cout << "Enter your name: ";
                cin.ignore();
                getline(cin, name);
                playGame(deck, board, name, 2500);
                break;
            }
            case 2: {
                int balance;
                if(loadGame(name, balance)) {
                    cout << "Welcome back, " << name << "!" << endl;
                    //resume game
                    playGame(deck, board, name, balance);
                } else {
                    cout << "No save game found." << endl;
                }
                break;
            }
            case 3: {
                rules();
                break;
            }
            case 4: {
                board.display();
                break;
            }
        } 
    }while(choice != 5);
    cout << "Thanks for playing!" << endl;
    //Save game
    board.save();
    return 0;
}

/*
 Function:    playGame
 Description:   Runs one full blackjack session — betting,
                dealing, insurance, blackjack, double down,
                hit/stand, dealer play, payouts, and session
                tats. Records the final balance to the board.
 Parameters:    deck    - shared deck to deal from
                board   - high-score board to record into
                name    - the player's name
                balance - starting balance for the session
 Returns:     none
 */
void playGame(Deck &deck, ScoreBoard &board, string name, int balance) {
    //Bet variable
    int bet;

    //Round counter
    int rounNum = 1;

    //Stat counters
    int wins = 0,
    losses = 0,
    pushes = 0,
    //Number of blackjacks
    bJacks = 0,
    //Number of hands played
    handsP = 0;

    //Initialize player and dealer
    HumanPlayer player(name);
    Dealer dealer;

    while(balance >= 10) {
        //Reset each round, hands, insurance, and rndOv don't carry between rounds.
        //Clear hands
        player.clearHand();
        dealer.clearHand();

        //insurance variable
        int insrnce = 0;

        //Round over bool
        bool rndOv = false;


        cout << "\n========== ROUND " << rounNum << " ==========" << endl;
        rounNum++;
        //check for reshuffle condition
        if(deck.cardsLeft() < 20) {
            cout << "Reshuffling deck..." << endl;
            deck.shuffle();
        }
        bool validBet = false;
        bool quit = false;
        //Display bet
        cout << "Balance: $" << balance << endl;
        //1. Place bet
        while(!validBet) {
            cout << "Place your bet ($10-$500): $";
            while(!(cin >> bet)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please enter a number: ";
            }
            //Quit game check
            if(bet == 0) {
                //Save progress
                saveGame(name, balance);
                cout << "Game saved!" << endl;
                quit = true;
                break;
            }
            try {
                if(bet < 10 || bet > 500) {
                    throw BadBet("Bet must be between $10 and $500.");
                }
                if(bet > balance) {
                    throw BadBet("You cannot bet more than your balance.");
                }
                validBet = true;
            }
            catch(BadBet &e) {
                cout << e.what() << endl;
            }
        }
        //Exit game loop
        if(quit) break;
        //2. Deal two cards to player and dealer

        queue<Player*> dealOrder;
        dealOrder.push(&player);
        dealOrder.push(&dealer);
        dealOrder.push(&player);
        dealOrder.push(&dealer);
        //Deal cards in queue order
        while(!dealOrder.empty()) {
            dealOrder.front()->addCard(deck.deal());
            dealOrder.pop();
        }
        //Increment hands played
        handsP++;
        //3. Show Dealer's hand
        cout << "Dealer shows: " << dealer.getCard(0) << endl;
        cout << "Dealers other card is face down." << endl;
        //4. Show players hand
        showHand(player, name);
        //Offer insurance if dealers shown card is an ace
        if(dealer.getCard(0).getValue() == 11) {
            char ins;
            cout << "Dealer is showing an Ace. Insure? (y/n): ";
            cin >> ins;
            if(ins == 'y') {
                insrnce = bet/2;
                cout << "Insurance bet: $" << insrnce << endl;
            }
        }
        //Check for Dealers blackjack
        if(dealer.getTotal() == 21) {
            //Show Dealers hidden card, settles insurance, end round early if needed.
            cout << "Dealer's hidden card: " << dealer.getCard(1) << endl;
            cout << "Dealer has Blackjack!" << endl;
            if(insrnce > 0) {
                cout << "Insurance pays $" << insrnce*2 << "." << endl;
                balance += insrnce*2;
            }
            if(player.getTotal() == 21) {
                cout << "You also have Blackjack. Push" << endl;
                //Increment pushes counter
                pushes++;
            } else {
                cout << "You lose your bet." << endl;
                balance -= bet;
                //Increment losses counter
                losses++;
            }
            rndOv = true;
        } else if(insrnce > 0) {
            cout << "Dealer does not have Blackjack. Insurance lost." << endl;
            balance -= insrnce;
        }
        //Only play out hand if the dealer did not already blackjack
        if(!rndOv) {
            //Check for blackjack
            if(player.getTotal() == 21) {
                cout << "Blackjack!" << endl;
                cout << "You win!" << endl;
                balance += bet * 1.5;
                //Increment counters
                bJacks++;
                wins++;
            } else {
                //5. offer double down, otherwise normal hit/stand
                char dd;
                cout << "Double down? (y/n): ";
                cin >> dd;
                if(dd == 'y' && bet*2 <= balance) {
                    bet *= 2;
                    cout << "Bet doubled to $" << bet << "." << endl;
                    player.addCard(deck.deal());
                    cout << "You drew: " << player.getCard(player.getCount() - 1) << endl;
                    cout << "Your total: " << player.getTotal() << endl;
                } else {
                    if(dd == 'y') {
                        cout << "Not enough balance to double down. Playing normally." << endl;
                    }
                    player.playTurn(deck);
                }
                //6. Check for bust
                if(player.getTotal() > 21) {
                //Bust message
                cout << "Bust! You lose." << endl;
                balance -= bet;
                //Increment loss counter
                losses++;
            } else {
                cout << "Dealer's turn to draw. " << endl;
                //Dealer draws till 17
                dealer.playTurn(deck);
                showHand(dealer, "Dealer");
                if(dealer.getTotal() > 21) {
                    cout << "Dealer busts! You win!" << endl;
                    balance += bet;
                    //Increment wins counter
                    wins++;
                } else if(player.getTotal() > dealer.getTotal()) {
                    cout << "You win!" << endl;
                    balance += bet;
                    //Increment wins counter
                    wins++;
                } else if(dealer.getTotal() > player.getTotal()) {
                    cout << "Dealer wins." << endl;
                    balance -= bet;
                    //Increment loss counter
                    losses++;
                }   
                else {
                    cout << "Push!" << endl;
                    //increment pushes counter
                    pushes++;
                    }
                }
            }
        }
    }
    if(balance < 10) {
        cout << "Game over! You're out of money!" << endl;
    }
    else{
        cout << "You cashed out with $" << balance << "!" << endl;
    }
    cout << "\n===== SESSION STATS =====" << endl;
    cout << "Hands played: " << handsP << endl;
    cout << "Wins:         " << wins << endl;
    cout << "Losses:       " << losses << endl;
    cout << "Pushes:       " << pushes << endl;
    cout << "Blackjacks:   " << bJacks << endl;
    cout << "=========================" << endl;
    board.addScore(player.getName(), balance);
    board.display();
}


/*
    Function: rules
    Description: Prints the ruleset for Blackjack
    Parameters: none
    return: none
*/
void rules() {
    cout << "-----------------------------------------BLACKJACK-----------------------------------------" << endl;
    cout << endl;
    cout << "Rules:" << endl;
    cout << "Every turn the player will recieve two face up cards while the dealer ";  
    cout << "recieves one card up and one card down." << endl;
    cout << "Number cards are counted at their face value, face cards as 10, ";
    cout << "and Aces as 1 or 11." << endl;
    cout << "Each turn, the player has the option to hit or stand." << endl;
    cout << "The player may draw as many times as they like, so long as their "; 
    cout << "hands value is not greater than 21." << endl;
    cout << "If the player hits, they will recieve another card. If they stand, ";
    cout << "the dealer reveals their other card." << endl;
    cout << "The dealer must always draw till his hand is worth 17 or more, ";
    cout << "regardless of the player's hand's value." << endl;
    cout << "If after drawing the dealers hand is still worth less than the players, ";
    cout << "or greater than 21, the player wins." << endl;
    cout << "If the players hand is worth less than the dealers, and the dealer ";
    cout << "is not required to hit, the dealer wins." << endl;
    cout << "A BlackJack, a starting hand of 21, results in an automatic win for the player ";
    cout << "and pays 1.5 times his bet." << endl;
    cout << "A tie results in a push. the players bet is returned." << endl;
    cout << "You may save and quit during your turn by selecting 'q'." << endl;
    cout << endl;
    cout << "-------------------------------------------------------------------------------------------" << endl;
    cout << endl;
}

/*
    Function: loadGame
    Description: Saves game to savefile,
                 converts int to char.
    Parameters: name - Players name
                balance - balance when game was saved 
    return: none
*/
void saveGame(string name, int balance) {
    ofstream file("savegame.txt");
    file << name << endl;
    file << balance << endl;
    file.close();
}

/*
    Function: loadGame
    Description: Loads game from savefile,
                 converts char to int.
    Parameters: name - Players name
                balance - balance when game was saved 
    return: bool
*/
bool loadGame(string &name, int &balance) {
    ifstream file("savegame.txt");
    if(!file) {
        return false;
    }
    string balStr;
    getline(file, name);
    getline(file, balStr);
    balance = stoi(balStr);
    file.close();
    return true;
}

/*
 Function:    showHand
 Description: Prints a player's hand and total, framed with
               a header. Works for any Player through the base
               reference (polymorphism), so it serves both the
               human player and the dealer.
 Parameters:  p     - the player whose hand to display
               label - name shown in the header
 Returns:     none
 */
void showHand(Player &p, string label) {
    cout << "----- " << label << "'s Hand -----" << endl;
    for(int i = 0; i < p.getCount(); i++) {
        cout << "  " << p.getCard(i) << endl;
    }
    cout << "  Total: " << p.getTotal() << endl;
    cout << "------------------------" << endl;
}