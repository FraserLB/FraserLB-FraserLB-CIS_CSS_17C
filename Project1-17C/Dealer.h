#ifndef DEALER_H
#define DEALER_H
#include "Player.h"

/**************************************************************
 * Dealer.h — Defines the Dealer class: a player with a
 *            unique ruleset for play during their turn
 **************************************************************/
class Dealer : public Player {
    public:
        //Default constructor
        Dealer();
        //Dealers playTurn, draws till total >= 17
        void playTurn(Deck &deck);
};
#endif