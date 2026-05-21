#include "SlidingPiece.h"
#include <cmath>

SlidingPiece::SlidingPiece(Color color, int x, int y, const std::string& name)
    : ChessPiece(color, x, y, name), m_boardContext(nullptr) {}

SlidingPiece::SlidingPiece(const SlidingPiece& other)
    : ChessPiece(other), m_boardContext(other.m_boardContext) {}

SlidingPiece& SlidingPiece::operator=(const SlidingPiece& other) {
    if (this != &other) {
        ChessPiece::operator=(other);
        m_boardContext = other.m_boardContext;
    }
    return *this;
}

void SlidingPiece::setBoardContext(const std::vector<ChessPiece*>* board) {
    m_boardContext = board;
}

bool SlidingPiece::isSameLine(int x, int y) const {
    return m_x == x || m_y == y;
}

bool SlidingPiece::isSameDiagonal(int x, int y) const {
    return std::abs(m_x - x) == std::abs(m_y - y);
}
