#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Deck.h"
#include "Hand.h"
using namespace std;

/**************************************************************
 * Player.h — Defines the Player class: is a parent to both
 *             HumanPlayer and Daler
 **************************************************************/
class Player {
    protected:
        Hand hand;      //Hand object
        string name;    //Players name
    public:
        Player(string n);                       //Constructor
        virtual void playTurn(Deck &deck) = 0;  //Virtual function
        void addCard(Card c);                   //Adds card object
        int getTotal();                         //Returns total
        int getCount();                         //Returns card count
        string getName();                       //Returns name
        Card getCard(int i);                    //Returns card object
        void clearHand();                       //Clears hand
};

#endif