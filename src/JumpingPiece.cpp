#include "JumpingPiece.h"

JumpingPiece::JumpingPiece(Color color, int x, int y, const std::string& name)
    : ChessPiece(color, x, y, name) {}

JumpingPiece::JumpingPiece(const JumpingPiece& other)
    : ChessPiece(other) {}

JumpingPiece& JumpingPiece::operator=(const JumpingPiece& other) {
    if (this != &other) {
        ChessPiece::operator=(other);
    }
    return *this;
}

std::string JumpingPiece::getPieceName() const {
    return ChessPiece::getPieceName() + " (jumping)";
}
