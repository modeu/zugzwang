#pragma once
#include "BitBoard.h"
#include <array>
#include <string>

namespace Zugzwang {

constexpr int MAX_HISTORY = 1024;

class Board {
    private:
        std::array<std::array<BitBoard, PIECE_TYPE_NB>, COLOR_NB> pieces;
        std::array<BitBoard, COLOR_NB + 1> occupancies;
        std::array<Piece, SQUARE_NB> pieceOn;
        
        Color sideToMove = WHITE;
        Square enPassantSquare = NO_SQUARE;
        CastlingRights castlingRights = NO_CASTLE;

        int halfMoveClock = 0;
        int fullMoveClock = 1;

    public:
        //Getter
        BitBoard getPiece(Color c, PieceType pt) const {return pieces[c][pt];}
        BitBoard getOccupancy(Color c) const {return occupancies[c];}
        Piece getPieceOn(Square sq) const {return pieceOn[sq];}

        Square getEnPassantSquare() const {return enPassantSquare;}
        Color getSideToMove() const {return sideToMove;}
        CastlingRights getCastlingRights() const {return castlingRights;}

        //Methods
        void updateOccupancies();
        void clearBoard();
        void parseFEN(const std::string &fen);
        void printBoard() const;

};


}