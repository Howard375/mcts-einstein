#include <ctime>
#include <iostream>

#include "Node.hpp"

using namespace std;

class MCTS{
public:
    MCTS(Node*, int); //constructor
    int *start(int); //start mcts and return step
private:
    Node *root;
    int req_vis;

    //MCTS steps
    void *selection(Node*, int);
    Node *expansion(Node*, int);
    int simulation(Node*);
    void backpropagation(Node*, int);

    //rollDice 0~5
    int rollDice();
};

MCTS::MCTS(Node *_root, int _req_vis)
    : root(_root), req_vis(_req_vis){
    srand(time(NULL));
}

int *MCTS::start(int dice){
    Node *now;
    //do mcts until vis = req_vis
    while(root -> get_vis() < req_vis){
        selection(root, dice);
    }

    //find step with max uct
    int *result = NULL;
    float maxuct = numeric_limits<float>::min();
    Node *tmp = root -> get_children(dice);
    while(tmp != NULL){
        if(tmp -> get_uct() > maxuct && tmp -> get_uct() != numeric_limits<float>::max()){
            maxuct = tmp -> get_uct();
            result = tmp -> get_pre_move();
        }
        tmp = tmp -> get_next();
    }
    
    return result;
}


void *MCTS::selection(Node *now, int dice){
    int win;
    Node *tmp;
    float maxuct;
    while(now -> get_children(dice)){
        maxuct = 0;
        tmp = now -> get_children(dice);
        do{
            if(maxuct < tmp -> get_uct()){
                maxuct = tmp -> get_uct();
                now = tmp;
            }
            tmp = tmp -> get_next();
        }while(tmp != NULL);
        dice = rollDice();
    }
    win = now -> get_chessboard() -> iswin();
    if(!win){
        now = expansion(now, dice);
        win = simulation(now);
    }
    backpropagation(now, win);
    return now;
}

Node *MCTS::expansion(Node *now, int dice){
    ChessBoard *chessboard = now -> get_chessboard();
    ChessBoard *generated_chessboard;
    Node *node = NULL;
    int tomove[2] = {-1, -1};
    int i, j;
    if(chessboard -> check_chess_alive(dice)){
        tomove[0] = dice;
    }else{
        for(int lower = dice - 1; lower >= 0; --lower){
            if(chessboard -> check_chess_alive(lower)){
                tomove[0] = lower;
                break;
            }
        }
        for(int higher = dice + 1; higher < 6; ++higher){
            if(chessboard -> check_chess_alive(higher)){
                tomove[1] = higher;
                break;
            }
        }
        int tmp = (dice - tomove[0]) - (tomove[1] - dice);
        if(tomove[0] != -1 && tmp < 0){
            tomove[1] = -1;
        }else if(tomove[1] != -1 && tmp > 0){
            tomove[0] = -1;
        }
    }
    for(int k = 0; k < 2; ++k){
        if(tomove[k] == -1){
            continue;
        }
        int current_posi = chessboard -> get_next_move_chessposi(tomove[k]);
        int next_posi;
        char current_move_team = chessboard -> get_next_move_team();
        for(i = 0; i < 3; ++i){
            if(chessboard -> check_chess_moveable(tomove[k], i)){
                generated_chessboard = new ChessBoard(*chessboard);
                generated_chessboard -> move_chess(tomove[k], i);
                next_posi = generated_chessboard -> get_next_move_chessposi(tomove[k]);
                generated_chessboard -> go_next_turn();
                if(node != NULL){
                    node -> set_next(new Node(current_posi, next_posi,
                        current_move_team, now, generated_chessboard));
                    node = node -> get_next();
                }else{
                    node = new Node(current_posi, next_posi,
                        current_move_team, now, generated_chessboard);
                    now -> set_children(dice, node);
                }
            }
        }
    }
    now -> get_children(dice) -> get_chessboard() -> iswin();
    return now -> get_children(dice);
}

int MCTS::simulation(Node *now){
    ChessBoard chessboard = *(now -> get_chessboard());
    int id, dice, dir, num;
    Chess *move_chess, *first_chess;
    while(!chessboard.iswin()){
        dice = rollDice();
        id = dice;
        num = 0;
        while(!chessboard.check_chess_alive(id)){
            ++num;
            if(rand() & 1){
                if(dice - num >= 0 && chessboard.check_chess_alive(dice - num)){
                    id = dice - num;
                }else if(dice + num < 6){
                    id = dice + num;
                }
            }else{
                if(dice + num < 6 && chessboard.check_chess_alive(dice + num)){
                    id = dice + num;
                }else if(dice - num >= 0){
                    id = dice - num;
                }
            }
        }
        do{
            dir = rand() % 3;
        }while(!chessboard.check_chess_moveable(id, dir));
        chessboard.move_chess(id, dir);
        chessboard.go_next_turn();
    }
    return chessboard.iswin();
}

void MCTS::backpropagation(Node *now, int win){
    int dval;
    char win_team = (win == 1)? 'B': 'R';
    if(now -> get_pre_move_team() == win_team){
        dval = 1;
    }else{
        dval = 0;
    }
    while(now != NULL){
        now -> update(dval);
        dval = (dval == 1)? 0: 1;
        now = now -> get_root();
    }
    return;
}

int MCTS::rollDice(){
    return rand() % 6;
}