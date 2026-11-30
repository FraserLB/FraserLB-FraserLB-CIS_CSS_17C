#include "Player.h"

//Constructor
Player::Player(string n) {
    name = n;
}

//Adds card
void Player::addCard(Card c) {
    hand.addCard(c);
}

//returns total
int Player::getTotal() {
    return hand.getTotal();
}

//Returns number of cards
int Player::getCount() {
    return hand.getCount();
}

//Returns name
string Player::getName() {
    return name;
}

//Returns card object
Card Player::getCard(int i) {
    return hand.getCard(i);
}

//Resets hand
void Player::clearHand() {
    hand.reset();
}