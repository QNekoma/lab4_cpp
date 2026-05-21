#ifndef KNIGHT_H
#define KNIGHT_H

#include "JumpingPiece.h"

class LAB3_API Knight : public JumpingPiece {
public:
    Knight(Color color, int x, int y, const std::string& name = "Knight");

    Knight(const Knight& other);
    Knight& operator=(const Knight& other);

    bool canMoveTo(int x, int y) const override;
    char getSymbol() const override;
};

#endif // KNIGHT_H
