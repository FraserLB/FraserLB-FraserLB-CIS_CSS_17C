#ifndef SCOREBOARD_H
#define SCOREBOARD_H
#include <string>
#include <map>
#include <functional>
using namespace std;

/**************************************************************
 * ScoreBoard.h — Defines the structure Record and class ScoreBoard
 * Records scores, saves, and loads them.
 **************************************************************/

class ScoreBoard {
    private:
        multimap<int, string, greater<int>> scores;
        //Max number of scores able to be held (static)
        static const int cap = 100;
    public:
        void addScore(string name, int balance);    //Adds score
        void display();                             //Displays score
        void save();                                //Saves given score
        void load();                                //Loads score
};

#endif