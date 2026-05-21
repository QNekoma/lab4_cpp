#include "Knight.h"
#include <cmath>

Knight::Knight(Color color, int x, int y, const std::string& name)
    : JumpingPiece(color, x, y, name) {}

Knight::Knight(const Knight& other) : JumpingPiece(other) {}

Knight& Knight::operator=(const Knight& other) {
    if (this != &other) {
        JumpingPiece::operator=(other);
    }
    return *this;
}

bool Knight::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y)) {
        return false;
    }
    int dx = std::abs(m_x - x);
    int dy = std::abs(m_y - y);
    return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

char Knight::getSymbol() const {
    return (m_color == Color::White) ? 'N' : 'n';
}
