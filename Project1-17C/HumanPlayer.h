#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H
#include "Player.h"

/**************************************************************
 * Hand.h — Defines the HumanPlayer class: contains human
 *          players turn algorithm
 **************************************************************/
class HumanPlayer : public Player {
    public:
        HumanPlayer(string n);          //Constructor
        void playTurn(Deck &deck);      //Players turn algorithm
};
#endif