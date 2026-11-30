#include <iostream>
#include "HumanPlayer.h"

//Default constructor
HumanPlayer::HumanPlayer(string n) : Player(n) {
}


/*  playTurn — Runs the human player's interactive turn. Loops,
           prompting to hit or stand each round. On a hit,
           deals a card, then reprints the full hand and the
           running total. The loop ends when the player
           stands or their total exceeds 21 (a bust).
    Parameters: deck - the deck to draw cards from
    Returns:    none

*/
void HumanPlayer::playTurn(Deck &deck) {
    char choice;
    do {
        Card c;
        cout << "Hit (h) or Stand (s): ";
        cin >> choice;
        if(choice == 'h') {
            //Adds cards from deck
            addCard(deck.deal());
            cout << "New Hand: " << endl;
            //Print each card in the updated hand
            for(int i = 0; i < hand.getCount(); i++) {
                c = hand.getCard(i);
                cout << c.getName() << " (" << c.getValue() << ")" << endl;
            }
            cout << "Total: " << getTotal() << endl;
        }
    } while(choice != 's' && getTotal() <= 21);
}