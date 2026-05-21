#include "Rook.h"

Rook::Rook(Color color, int x, int y, const std::string& name)
    : SlidingPiece(color, x, y, name) {}

Rook::Rook(const Rook& other) : SlidingPiece(other) {}

Rook& Rook::operator=(const Rook& other) {
    if (this != &other) {
        SlidingPiece::operator=(other);
    }
    return *this;
}

bool Rook::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y) || (m_x == x && m_y == y)) {
        return false;
    }
    if (!isSameLine(x, y)) {
        return false;
    }
    if (m_boardContext) {
        return isClearPath(m_x, m_y, x, y, *m_boardContext);
    }
    return true;
}

char Rook::getSymbol() const {
    return (m_color == Color::White) ? 'R' : 'r';
}

std::string Rook::getPieceName() const {
    return "Rook: " + m_name;
}
