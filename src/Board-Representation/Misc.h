#pragma once
#include <cstdint>
#include <cassert>

namespace Zugzwang {


//-------------Datatype definition---------------------
using BitBoard = uint64_t;
using Move = uint32_t;

enum Square : uint8_t {
    A1, B1, C1, D1, E1, F1, G1, H1, 
    A2, B2, C2, D2, E2, F2, G2, H2, 
    A3, B3, C3, D3, E3, F3, G3, H3, 
    A4, B4, C4, D4, E4, F4, G4, H4, 
    A5, B5, C5, D5, E5, F5, G5, H5, 
    A6, B6, C6, D6, E6, F6, G6, H6, 
    A7, B7, C7, D7, E7, F7, G7, H7, 
    A8, B8, C8, D8, E8, F8, G8, H8, 
    SQUARE_NB, NO_SQUARE = 255
};

enum PieceType : uint8_t {
    PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING,
    PIECE_TYPE_NB
};

enum Color : uint8_t {
    WHITE, BLACK,
    COLOR_NB
};

enum Piece : uint8_t {
    WPAWN, WKNIGHT, WBISHOP, WROOK, WQUEEN, WKING,
    BPAWN, BKNIGHT, BBISHOP, BROOK, BQUEEN, BKING,
    NO_PIECE
};

enum CastlingRights : uint8_t {
    NO_CASTLE = 0b0000,
    CASTLE_WK = 0b0001,
    CASTLE_WQ = 0b0010,
    CASTLE_BK = 0b0100,
    CASTLE_BQ = 0b1000
};


//---------Helper Functions---------------
constexpr Color operator~(Color c) {
    return static_cast<Color>(c ^ 1);
}

constexpr int fileOf(Square sq) {return sq % 8;}
constexpr int rankOf(Square sq) {return sq / 8;}

constexpr Square makeSquare(int file, int rank) {
    return static_cast<Square>(rank * 8 + file);
}

constexpr Piece makePiece(Color c, PieceType pt) {
    return static_cast<Piece>(static_cast<int>(c) * static_cast<int>(PIECE_TYPE_NB) + static_cast<int>(pt));
}

constexpr Color colorOf(Piece p) {
    assert(p < NO_PIECE);
    return static_cast<Color>(static_cast<int>(p) / static_cast<int>(PIECE_TYPE_NB));
}

constexpr PieceType typeOf(Piece p) {
    assert(p < NO_PIECE);
    return static_cast<PieceType>(static_cast<int>(p) % static_cast<int>(PIECE_TYPE_NB));
}

constexpr BitBoard squareBB(Square sq) {
    assert(sq < SQUARE_NB);
    return (1ULL << sq);
}

constexpr CastlingRights operator|(CastlingRights a, CastlingRights b) {
    return static_cast<CastlingRights>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
}

constexpr CastlingRights operator&(CastlingRights a, CastlingRights b) {
    return static_cast<CastlingRights>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
}

constexpr CastlingRights& operator|=(CastlingRights& a, CastlingRights b) {
    return a = a | b;
}

constexpr CastlingRights& operator&=(CastlingRights& a, CastlingRights b) {
    return a = a & b;
}

constexpr CastlingRights& operator&=(CastlingRights& a, int b) {
    return a = a & static_cast<CastlingRights>(b);
}



}