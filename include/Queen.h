#ifndef QUEEN_H
#define QUEEN_H

#include "SlidingPiece.h"
#include "CombinedPiece.h"

class LAB3_API Queen : public SlidingPiece, public CombinedPiece {
public:
    Queen(Color color, int x, int y, const std::string& name = "Queen");

    Queen(const Queen& other);
    Queen& operator=(const Queen& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
    std::string getPieceName() const override;

    bool canSlideStraight() const override;
    bool canSlideDiagonal() const override;
    const char* getMovementType() const override;
};

#endif // QUEEN_H
