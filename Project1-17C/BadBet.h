#ifndef BADBET_H
#define BADBET_H
#include <string>
using namespace std;

/**************************************************************
 * BadBet.h — Defines the BadBet class - used to output
 * message when an out of bounds bet is placed.
 **************************************************************/
class BadBet {
    private:
        //error message describing the bad bet
        string message;
    public:
        //Constructor, stores the error message
        BadBet(string m) {
            message = m;
        }
        //Returns the stored error message
        string what() {
            return message;
        }
};

#endif