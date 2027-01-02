#include <iostream>
#include <vector>
#include <math.h>


using namespace std;


enum struct Side {
    Black,
    White,
};


const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


struct Piece {
    char icon;
    Side color;

    Piece(char _icon, Side _color) : color(_color) {
        icon = color == Side::Black ? tolower(_icon) : _icon;
    }
};


struct King : Piece {
    King(Side _color) : Piece('K', _color) {};
};

struct Queen : Piece {
    Queen(Side _color) : Piece('Q', _color) {};
};

struct Rook : Piece {
    Rook(Side _color) : Piece('R', _color) {};
};

struct Bishop : Piece {
    Bishop(Side _color) : Piece('B', _color) {};
};

struct Knight : Piece {
    Knight(Side _color) : Piece('N', _color) {};
};

struct Pawn : Piece {
    Pawn(Side _color) : Piece('P', _color) {};
};


struct Board {
    vector<Piece*> pieces;

    Board() : pieces(64) {

        // Black royals
        pieces[0] = new Rook(Side::Black);
        pieces[1] = new Knight(Side::Black);
        pieces[2] = new Bishop(Side::Black);
        pieces[3] = new Queen(Side::Black);
        pieces[4] = new King(Side::Black);
        pieces[5] = new Bishop(Side::Black);
        pieces[6] = new Knight(Side::Black);
        pieces[7] = new Rook(Side::Black);

        // Black pawns
        pieces[8] = new Pawn(Side::Black);
        pieces[9] = new Pawn(Side::Black);
        pieces[10] = new Pawn(Side::Black);
        pieces[11] = new Pawn(Side::Black);
        pieces[12] = new Pawn(Side::Black);
        pieces[13] = new Pawn(Side::Black);
        pieces[14] = new Pawn(Side::Black);
        pieces[15] = new Pawn(Side::Black);

        // White pawns
        pieces[48] = new Pawn(Side::White);
        pieces[49] = new Pawn(Side::White);
        pieces[50] = new Pawn(Side::White);
        pieces[51] = new Pawn(Side::White);
        pieces[52] = new Pawn(Side::White);
        pieces[53] = new Pawn(Side::White);
        pieces[54] = new Pawn(Side::White);
        pieces[55] = new Pawn(Side::White);

        // White royals
        pieces[56] = new Rook(Side::White);
        pieces[57] = new Knight(Side::White);
        pieces[58] = new Bishop(Side::White);
        pieces[59] = new Queen(Side::White);
        pieces[60] = new King(Side::White);
        pieces[61] = new Bishop(Side::White);
        pieces[62] = new Knight(Side::White);
        pieces[63] = new Rook(Side::White);
    }


    string draw() {
        string board;

        for (int y = -1; y < 9; y++) {
            for (int x = -1; x < 9; x++) {

                // Top and bottom borders
                if (y == -1 || y == 8) {
                    if (x == -1 && y != 8) {
                        board += '\n';
                        board += Y_SYMBOL;
                    } else if (x == 8) {
                        board += Y_SYMBOL;
                        board += '\n';
                    } else {
                        board += Y_SYMBOL;
                    }
                    continue;

                // Left borders
                } else if (x == -1) {
                    board += X_SYMBOL;
                    continue;

                // Right borders
                } else if (x == 8) {
                    board += X_SYMBOL;
                    board += '\n';
                    continue;
                }

                int index = y * 8 + x;
                Piece* p = pieces[index];

                if (p == nullptr) {
                    board += ' ';
                } else {
                    board += p->icon;
                }

            }
        }

        return board;
    }


    string toNotation(int index) {
        return "ABCDEFGH"[index / 8] + to_string(ceil(static_cast<double>(index) / 8.0));
    }
};


int main() {

    Board* board = new Board();
    cout << board->draw();

    return 0;
}