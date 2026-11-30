#ifndef DECK_H
#define DECK_H
#include "Card.h"
#include <deque>
#include <stack>

/**************************************************************
 * Deck.h — Defines the Deck class: a deck of Card objects that
 *          shuffles and deals it's cards out
 **************************************************************/
class Deck {
    private:
        //Constant for size of a standard playing card deck
        static const int DECK_SIZE = 52;
        //List of card objects
        std::deque<Card> cards;
        //Discared cards
        std::stack<Card> discarded;
    public:
        Deck();             //Default constructor
        void shuffle();     //Shuffles deck
        Card deal();        //Deals card from deck
        int cardsLeft();    //Tracks number of cards left in deck
};
#endif