
#include <iostream>
#include <iomanip>
#include <fstream>
#include <set>
#include <utility>
#include <algorithm>
#include "ScoreBoard.h"

//Adds score to scoreboard
void ScoreBoard::addScore(string name, int balance) {
    if(scores.size() < cap) {
        scores.insert(make_pair(balance, name));
    }
}

//Displays high scores
void ScoreBoard::display() {
    cout << "\n==================================" << endl;
    cout << "            HIGH SCORES           " << endl;
    cout << "==================================" << endl;
    cout << left << setw(6) << "Rank"
         << setw(20) << "Name"
         << "Balance" << endl;
         cout << "----------------------------------" << endl;

    int rank = 1;
    set<string> players;

    for(multimap<int, string, greater<int>>::const_iterator it = scores.cbegin();
        it != scores.cend(); ++it) {

        cout << left << setw(6) << rank
             << setw(20) << it->second
             << "$" << it->first << endl;

        players.insert(it->second);
        rank++;
    }
    cout << "==================================\n" << endl;

}

//Save function
void ScoreBoard::save() {
    ofstream file("scores.txt");

    for_each(scores.cbegin(), scores.cend(),
        [&file](const pair<const int, string>& record) {
            file << record.second << endl;
            file << record.first << endl;
        });
    
    file.close();
}

//Load function
void ScoreBoard::load() {
    ifstream file("scores.txt");
    if(!file) {
        return;
    }
    
    scores.clear();

    string name, balStr;
    while(getline(file, name) && getline(file, balStr)) {
        addScore(name, stoi(balStr));
    }
    file.close();
}
