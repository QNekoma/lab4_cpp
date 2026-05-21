#ifndef PAWN_H
#define PAWN_H

#include "ChessPiece.h"

class LAB3_API Pawn : public ChessPiece {
public:
    Pawn(Color color, int x, int y, const std::string& name = "Pawn");

    Pawn(const Pawn& other);
    Pawn& operator=(const Pawn& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
    std::string getPieceName() const override;
};

#endif // PAWN_H
