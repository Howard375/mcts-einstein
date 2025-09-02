#include <limits>
#include <cmath>

#include "ChessBoard.hpp"

class Node{
public:
    //constructor and destructor
    Node(ChessBoard*);
    Node(int, int, char, Node*, ChessBoard*);
    ~Node();

    //get some attributes
    int get_vis();
    float get_uct();
    int *get_pre_move(); //get pre step with pre posi and current posi
    char get_pre_move_team(); //get pre move team
    ChessBoard *get_chessboard(); //get current chessboard
    Node *get_root(); //get root of this node
    Node *get_next(); //get other children with same dice num (children[dice] is a LinkedNode)
    Node *get_children(int); //get children with dice num

    //set things about LinkedNode
    void set_next(Node*);
    void set_children(int, Node*);

    //update vis val and uct
    void recalculate_uct();
    void update(int);
private:
    int val = 0; //value of the Node
    int vis = 0; //times of visit of the Node
    double uct; //uct of the Node
    int pre_move[2] = {0}; //0 pre posi 1 current posi
    char pre_move_team; //pre move team
    ChessBoard *chessboard; //current chessboard

    Node *root = NULL; //root
    Node *next = NULL; //LinkedNode
    Node *children[6] = {NULL}; //store LinkedNode head. Each num corr. a dicepoint.
};

Node::Node(ChessBoard *_chessboard)
    : chessboard(_chessboard) {
}
Node::Node(int _pre_posi, int _current_posi, char _pre_move_team, Node *_root, ChessBoard *_chessboard)
    : pre_move_team(_pre_move_team), root(_root), chessboard(_chessboard) {
    pre_move[0] = _pre_posi;
    pre_move[1] = _current_posi;
    uct = std::numeric_limits<float>::max();
}
Node::~Node() {
    delete(chessboard);
    if(next != NULL){
        delete(next);
    }
    for(int i = 0; i < 6; ++i){
        delete(children[i]);
    }
}

int Node::get_vis() { return vis; }
float Node::get_uct() { return uct; }
int *Node::get_pre_move() { return pre_move; }
char Node::get_pre_move_team() { return pre_move_team; }
ChessBoard *Node::get_chessboard() { return chessboard; }
Node *Node::get_root() { return root; }
Node *Node::get_next() { return next; }
Node *Node::get_children(int id) { return children[id]; }

void Node::set_next(Node* _next) { next = _next; }
void Node::set_children(int id, Node *_children) { children[id] = _children; }

void Node::recalculate_uct() {
    uct = val / (vis + 0.0) + sqrt(2.0 * log(root -> get_vis()) / vis);
}
void Node::update(int dval) {
    val += dval;
    ++vis;
    Node *tmp;
    for(int i = 0; i < 6; ++i){
        tmp = children[i];
        while(tmp != NULL && tmp -> get_vis() != 0){
            tmp -> recalculate_uct();
            tmp = tmp -> get_next();
        }
    }
}
