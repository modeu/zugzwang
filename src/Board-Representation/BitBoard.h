#pragma once
#include "Misc.h"
#include <bit>

namespace Zugzwang {

constexpr int countBits(BitBoard bb) {
    return std::popcount(bb);
}

constexpr Square getLSB(BitBoard bb) {
    assert(bb != 0);
    return static_cast<Square>(std::countr_zero(bb));
}

constexpr Square getMSB(BitBoard bb) {
    assert(bb != 0);
    return static_cast<Square>(63 - std::countl_zero(bb));
}

inline Square popLSB(BitBoard &bb) {
    Square square = getLSB(bb);
    bb &= bb - 1;
    return square;
}

}