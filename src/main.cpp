#include <iostream>
#include <string>
#include <sstream>

#include "MCTS.hpp"

using namespace std;

int main(){
    string line;
    stringstream ss;
    char color;
    int dice;
    int posi[12] = {};

    while(true){
        //read command
        getline(cin, line);
        ss.clear();
        ss.str("");
        ss << line;
        ss >> line;
        if(line == "exit"){
            return 0;
        }
        if(line == "ini"){
            ss >> color;
            if(color == 'R'){
                cout << "1 2 3 6 7 11\n";
            }else{
                cout << "25 24 23 20 19 15\n";
            }
        }else if(line == "get"){
            ss >> color;
            ss >> dice;

            --dice;
            for(int i = 0; i < 12; ++i){
                ss >> posi[i];
            }
            //initial chessboard and start search
            ChessBoard *init = new ChessBoard(color, posi);
            Node *node = new Node(init);
            //change here to increase or decrease the vis of first node
            MCTS *mcts = new MCTS(node, 250000); // <- here
            int *res = mcts -> start(dice);
            //output
            cout << res[0] << " " <<  res[1] << endl;
            delete(mcts);
            delete(node);
        }
    }
}