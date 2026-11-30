#include <cstdlib>
#include "Hand.h"

//Constructor
Hand::Hand() {
    total = 0;
    aces = 0;
}

//Adds card to hand, increments number of cards, adjust total and adjusts for aces
void Hand::addCard(Card c) {
    cards.push_back(c);
    total += c.getValue();
    if(c.getValue() == 11) {
        aces++;
    }
    
    if(total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }
}

//Returns total
int Hand::getTotal() {
    return total;
}

//Returns count
int Hand::getCount() {
    return cards.size();
}

Card Hand::getCard(int i) {
    if(i < 0 || i >= getCount()) {
        throw std::out_of_range("Invalid card index");
    }

    std::list<Card>::const_iterator it = cards.cbegin();
    std::advance(it, i);

    return *it;
}

//Resets hand
void Hand::reset() {
    cards.clear();
    total = 0;
    aces = 0;
}