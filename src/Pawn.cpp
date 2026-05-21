#include "Pawn.h"

Pawn::Pawn(Color color, int x, int y, const std::string& name)
    : ChessPiece(color, x, y, name) {}

Pawn::Pawn(const Pawn& other) : ChessPiece(other) {}

Pawn& Pawn::operator=(const Pawn& other) {
    if (this != &other) {
        ChessPiece::operator=(other);
    }
    return *this;
}

bool Pawn::canMoveTo(int x, int y) const {
    if (!isOnBoard(x, y)) {
        return false;
    }
    int forward = (m_color == Color::White) ? 1 : -1;
    if (x == m_x && y == m_y + forward) {
        return true;
    }
    if (m_color == Color::White && m_y == 1 && x == m_x && y == m_y + 2 * forward) {
        return true;
    }
    if (m_color == Color::Black && m_y == 6 && x == m_x && y == m_y + 2 * forward) {
        return true;
    }
    return false;
}

char Pawn::getSymbol() const {
    return (m_color == Color::White) ? 'P' : 'p';
}

std::string Pawn::getPieceName() const {
    return "Pawn: " + m_name;
}
