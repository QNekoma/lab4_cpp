#ifndef KING_H
#define KING_H

#include "SlidingPiece.h"

class LAB3_API King : public SlidingPiece {
public:
    King(Color color, int x, int y, const std::string& name = "King");

    King(const King& other);
    King& operator=(const King& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
    std::string getPieceName() const override;
    std::string getSlideDescription() const override;
};

#endif // KING_H
