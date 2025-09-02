#include <cstdbool>

#include "Chess.hpp"

class ChessBoard{
public:
    //constructor and destructor
    ChessBoard();
    ChessBoard(char, int*);
    ChessBoard(const ChessBoard&); //copy constructor used in simulation and expasion
    ~ChessBoard();

    //get atrribute
    char get_next_move_team(); //get next move team
    int get_next_move_chessposi(int); //get next move chess's position with id

    //things to do with chess
    bool check_chess_alive(int); //check chess isalive with id
    bool check_chess_moveable(int, int); //check chess(id) moveable with direction(id)
    void move_chess(int, int); //move chess(id) with direction(id)
    void go_next_turn(); //change current move team
    int iswin(); //check board end or not
private:
    Chess *chesses[12];
    Chess **next_move_chesses;
};

ChessBoard::ChessBoard() {}
ChessBoard::ChessBoard(char _next, int *_chess_posi) {
    if(_next == 'B'){
        next_move_chesses = chesses;
    }else{
        next_move_chesses = chesses + 6;
    }
    for(int i = 0; i < 12; ++i){
        if(i < 6){
            chesses[i] = new BlueChess(_chess_posi[i]);
        }else{
            chesses[i] = new RedChess(_chess_posi[i]);
        }
    }
}
ChessBoard::ChessBoard(const ChessBoard& other) : ChessBoard() {
    for(int i = 0; i < 12; ++i){
        chesses[i] = other.chesses[i] -> clone();
    }
    if(other.next_move_chesses == other.chesses){
        next_move_chesses = chesses;
    }else{
        next_move_chesses = chesses + 6;
    }
}
ChessBoard::~ChessBoard() {
    for(int i = 0; i < 12; ++i){
        delete(chesses[i]);
    }
}

char ChessBoard::get_next_move_team() { return (next_move_chesses == chesses)? 'B': 'R'; }
int ChessBoard::get_next_move_chessposi(int id) { return next_move_chesses[id] -> get_posi(); }

bool ChessBoard::check_chess_alive(int id) { return next_move_chesses[id] -> isalive(); }
bool ChessBoard::check_chess_moveable(int dice_num, int dir) {
    return next_move_chesses[dice_num] -> moveable(dir);
}
void ChessBoard::move_chess(int dice_num, int dir){
    next_move_chesses[dice_num] -> move(dir);
    Chess **moved_chess = next_move_chesses + dice_num;
    for(int i = 0; i < 12; ++i){
        if(chesses + i == moved_chess){
            continue;
        }else{
            if(chesses[i] -> get_board() == (*moved_chess) -> get_board()){
                chesses[i] -> eaten();
            }
        }
    }
}
void ChessBoard::go_next_turn(){
    next_move_chesses = (next_move_chesses == chesses)? chesses + 6: chesses;
}
int ChessBoard::iswin(){ //0 draw, 1 blue, 2 red
    Chess **tmp = chesses + 6;
    bool B_ace = true, R_ace = true;
    for(int i = 0; i < 6; ++i){
        if(chesses[i] -> isalive()){
            B_ace = false;
            if(chesses[i] -> get_board() == Chess::posimap[1]){
                return 1;
            }
        }
        if(tmp[i] -> isalive()){
            R_ace = false;
            if(tmp[i] -> get_board() == Chess::posimap[25]){
                return 2;
            }
        }
    }
    if(R_ace){
        return 1;
    }
    if(B_ace){
        return 2;
    }
    return 0;
}