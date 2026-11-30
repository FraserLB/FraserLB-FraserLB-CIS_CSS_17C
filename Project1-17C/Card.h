#ifndef CARD_H
#define CARD_H
#include <string>
#include <iostream>
using namespace std;


/*
 * Card.h — Defines the Card class: a single playing card
 *          with a name and a blackjack value.
 */
class Card {
    private:
    //Card's name
        string name;
        //Card's value (2-11)
        int value;
    public:
        //Default constructor
        Card();
        //Constructor             
        Card(string n, int v);
        //Returns card's name
        string getName();
        //Returns card's value
        int getValue();
        //Compariosn operators
        bool operator<(const Card & other);
        bool operator>(const Card & other);
        bool operator==(const Card & other);
        //Friend operator, prints a card as "Name (value)"
        friend ostream& operator<<(ostream &out, const Card &c);
};
#endif