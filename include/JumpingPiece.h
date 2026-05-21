/**
 * @file JumpingPiece.h
 * @brief Промежуточный класс — фигура с прыжковым ходом
 */
#ifndef JUMPING_PIECE_H
#define JUMPING_PIECE_H

#include "ChessPiece.h"

class LAB3_API JumpingPiece : public ChessPiece {
public:
    JumpingPiece(Color color, int x, int y, const std::string& name);

    JumpingPiece(const JumpingPiece& other);
    JumpingPiece& operator=(const JumpingPiece& other);

    virtual int getJumpDistance() const { return 3; }
    std::string getPieceName() const override;
};

#endif // JUMPING_PIECE_H
