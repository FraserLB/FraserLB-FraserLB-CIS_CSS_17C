#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <random>
#include "Deck.h"

//Constructor: Fills the deck with card objects, each containing a suit, rank, and value
Deck::Deck() {
    string suits[] = {"Hearts", "Diamonds", "Spades", "Clubs"};
    string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10",
                      "Jack", "Queen", "King", "Ace"};
    int values[] = {2,3,4,5,6,7,8,9,10,10,10,10,11};

    for(int s = 0; s < 4; s++) {
        for(int r = 0; r < 13; r++) {
            string flName = ranks[r] + " of " + suits[s];
            cards.push_back(Card(flName, values[r]));
        }
    }
}

//Shuffle
void Deck::shuffle() {
    //return cards to deck
    while(!discarded.empty()) {
        cards.push_back(discarded.top());
        discarded.pop();
    }

    //Shuffle restored deck
    static default_random_engine generator(time(0));
    std::shuffle(cards.begin(), cards.end(), generator);
}

//Deal: Returns a card and increments the top of the deck
Card Deck::deal() {
    if(cards.empty()) {
        throw std::out_of_range("Deck is empty");
    }

    Card dealt = cards.front();
    cards.pop_front();
    discarded.push(dealt);

    return dealt;
}

//Returns the number of cards left in the deck
int Deck::cardsLeft() {
    return cards.size();
}