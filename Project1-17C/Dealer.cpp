#include "Dealer.h"

//Default constructor
Dealer::Dealer() : Player("Dealer"){}

//Dealers playTurn. Dealer adds cards into their hand until total >= 17
void Dealer::playTurn(Deck &deck) {
    while(getTotal() < 17) {
        addCard(deck.deal());
    }
}