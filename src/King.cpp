#include "King.h"
#include <cmath>

King::King(Color color, int x, int y, const std::string& name)
    : SlidingPiece(color, x, y, name) {}

King::King(const King& other) : SlidingPiece(other) {}

King& King::operator=(const King& other) {
    if (this != &other) {
        SlidingPiece::operator=(other);
    }
    return *this;
}

bool King::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y) || (m_x == x && m_y == y)) {
        return false;
    }
    int dx = std::abs(m_x - x);
    int dy = std::abs(m_y - y);
    return dx <= 1 && dy <= 1;
}

char King::getSymbol() const {
    return (m_color == Color::White) ? 'K' : 'k';
}

std::string King::getPieceName() const {
    return "King: " + m_name;
}

std::string King::getSlideDescription() const {
    return "king — one square";
}
