/**
 * @file SlidingPiece.h
 * @brief Промежуточный класс — фигура со скольжением
 */
#ifndef SLIDING_PIECE_H
#define SLIDING_PIECE_H

#include "ChessPiece.h"
#include <vector>

class LAB3_API SlidingPiece : public ChessPiece {
public:
    SlidingPiece(Color color, int x, int y, const std::string& name);

    SlidingPiece(const SlidingPiece& other);
    SlidingPiece& operator=(const SlidingPiece& other);

    virtual std::string getSlideDescription() const { return "sliding piece"; }
    void setBoardContext(const std::vector<ChessPiece*>* board);

protected:
    bool isSameLine(int x, int y) const;
    bool isSameDiagonal(int x, int y) const;

    const std::vector<ChessPiece*>* m_boardContext;
};

#endif // SLIDING_PIECE_H
