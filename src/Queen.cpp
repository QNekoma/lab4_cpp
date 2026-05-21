#include "Queen.h"

Queen::Queen(Color color, int x, int y, const std::string& name)
    : SlidingPiece(color, x, y, name) {}

Queen::Queen(const Queen& other) : SlidingPiece(other) {}

Queen& Queen::operator=(const Queen& other) {
    if (this != &other) {
        SlidingPiece::operator=(other);
    }
    return *this;
}

bool Queen::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y) || (m_x == x && m_y == y)) {
        return false;
    }
    if (!isSameLine(x, y) && !isSameDiagonal(x, y)) {
        return false;
    }
    if (m_boardContext) {
        return isClearPath(m_x, m_y, x, y, *m_boardContext);
    }
    return true;
}

char Queen::getSymbol() const {
    return (m_color == Color::White) ? 'Q' : 'q';
}

std::string Queen::getPieceName() const {
    return "Queen: " + m_name;
}

bool Queen::canSlideStraight() const { return true; }

bool Queen::canSlideDiagonal() const { return true; }

const char* Queen::getMovementType() const { return "queen-combined"; }
