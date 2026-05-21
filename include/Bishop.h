#ifndef BISHOP_H
#define BISHOP_H

#include "SlidingPiece.h"

class LAB3_API Bishop : public SlidingPiece {
public:
    Bishop(Color color, int x, int y, const std::string& name = "Bishop");

    Bishop(const Bishop& other);
    Bishop& operator=(const Bishop& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
    std::string getPieceName() const override;
};

#endif // BISHOP_H
