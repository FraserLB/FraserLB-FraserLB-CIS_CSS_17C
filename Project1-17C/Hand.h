#ifndef HAND_H
#define HAND_H
#include "Card.h"
#include <string>
#include <list>
using namespace std;

/**************************************************************
 * Hand.h — Defines the Hand class: the hand of each player,
 *          Human and dealer.
 **************************************************************/
class Hand {
    private:
        std::list<Card> cards;     //Array of Card objects
        int total;         //Total value of hand
        int aces;            //Number of aces in hand
    public:
        Hand();
        void addCard(Card c);   //Recieve dealt card and update totals
        int getTotal();         //Returns total
        int getCount();         //Returns count
        Card getCard(int i);    //Returns card object
        void reset();           //Resets hand
};
#endif