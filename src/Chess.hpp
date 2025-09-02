#include <cstdbool>

#define BOARD_MASK 4226793208
//BOARD_MASK (int32)
/*
111110
111110
111110
111110
11111000
*/

class Chess{
public:
    static const unsigned int board_mask; //to determine the step
    static const unsigned int posimap[26]; //position to bitboard
    static short int board_moves[3]; //3 direction chess can move

    //constructor and destructor
    Chess();
    Chess(int);
    Chess(const Chess&); //copy constructor
    virtual ~Chess();
    virtual Chess* clone(); //copy with pointer

    unsigned int get_board(); //get chess's bitboard
    int get_posi(); //get chess's position
    bool isalive(); //check chess alive

    virtual bool moveable(int); //check chess moveable with direction(id)
    virtual void move(int); //move chess withe direction(id)
    void eaten(); //eat the chess
protected:
    unsigned int board;
};
class RedChess : public Chess{
public:
    RedChess(int);
    RedChess(const RedChess&);
    Chess* clone();

    bool moveable(int);
    void move(int);
};
class BlueChess : public Chess{
public:
    BlueChess(int);
    BlueChess(const BlueChess&);
    Chess* clone();
    bool moveable(int);
    void move(int);
};

const unsigned int Chess::board_mask = BOARD_MASK;
short int Chess::board_moves[3] = {1, 6, 7};
const unsigned int Chess::posimap[26] = { 0,
    2147483648, 1073741824, 536870912, 268435456, 134217728,
    33554432, 16777216, 8388608, 4194304, 2097152,
    524288, 262144, 131072, 65536, 32768,
    8192, 4096, 2048, 1024, 512,
    128, 64, 32, 16, 8,
};

Chess::Chess() {}
Chess::Chess(int _posi) : board(posimap[_posi]) {}
Chess::Chess(const Chess &other) : board(other.board) {}
Chess::~Chess() {}
Chess* Chess::clone() { return new Chess(*this); }

unsigned int Chess::get_board() { return board; }
int Chess::get_posi(){
    for(int i = 1; i < 26; ++i){
        if(board == posimap[i]){
            return i;
        }
    }
    return 0;
}
bool Chess::isalive() { return board != 0; }

bool Chess::moveable(int) { return false; }
void Chess::move(int) {}
void Chess::eaten() { board = 0; }

RedChess::RedChess(int _posi) : Chess(_posi) {}
RedChess::RedChess(const RedChess& other) : Chess(other) {}
Chess* RedChess::clone() { return new RedChess(*this); }

bool RedChess::moveable(int dir){
    if((board >> board_moves[dir]) & board_mask){
        return true;
    }else{
        return false;
    }
}
void RedChess::move(int dir){
    board = board >> board_moves[dir];
}

BlueChess::BlueChess(int _posi) : Chess(_posi) {}
BlueChess::BlueChess(const BlueChess& other) : Chess(other) {}
Chess* BlueChess::clone() { return new BlueChess(*this); }

bool BlueChess::moveable(int dir){
    if((board << board_moves[dir]) & board_mask){
        return true;
    }else{
        return false;
    }
}
void BlueChess::move(int dir){
    board = board << board_moves[dir];
}
