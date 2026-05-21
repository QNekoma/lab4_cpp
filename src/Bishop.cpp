#include "Bishop.h"

Bishop::Bishop(Color color, int x, int y, const std::string& name)
    : SlidingPiece(color, x, y, name) {}

Bishop::Bishop(const Bishop& other) : SlidingPiece(other) {}

Bishop& Bishop::operator=(const Bishop& other) {
    if (this != &other) {
        SlidingPiece::operator=(other);
    }
    return *this;
}

bool Bishop::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y) || (m_x == x && m_y == y)) {
        return false;
    }
    if (!isSameDiagonal(x, y)) {
        return false;
    }
    if (m_boardContext) {
        return isClearPath(m_x, m_y, x, y, *m_boardContext);
    }
    return true;
}

char Bishop::getSymbol() const {
    return (m_color == Color::White) ? 'B' : 'b';
}

std::string Bishop::getPieceName() const {
    return "Bishop: " + m_name;
}
