#ifndef ROOK_H
#define ROOK_H

#include "SlidingPiece.h"

class LAB3_API Rook : public SlidingPiece {
public:
    Rook(Color color, int x, int y, const std::string& name = "Rook");

    Rook(const Rook& other);
    Rook& operator=(const Rook& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
    std::string getPieceName() const override;
};

#endif // ROOK_H
