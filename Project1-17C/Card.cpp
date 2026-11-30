#include "Card.h"

//Default constructor — creates an empty card
Card::Card() {
    name = "";
    value = 0;
}

//Constructor — sets the card's name and value
Card::Card(string n, int v) {
    name = n;
    value = v;
}

//Returns the card's name
string Card::getName() {
    return name;
}

//Returns the card's blackjack value
int Card::getValue() {
    return value;
}

//Compares two cards by value (less than)
bool Card::operator<(const Card & other) {
    return value < other.value;
}

//Compares two cards by value (greater than)
bool Card::operator>(const Card & other) {
    return value > other.value;
}

//Compares two cards by value (equal)
bool Card::operator==(const Card & other) {
    return value == other.value;
}

//Friend operator — prints a card as "Name (value)"; friend so it can read private members
ostream& operator<<(ostream &out, const Card &c) {
    out << c.name << " (" << c.value << ")";
    return out;
}
