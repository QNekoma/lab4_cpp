/**
 * @file CombinedPiece.h
 * @brief Интерфейс фигуры с комбинированным скольжением (для множественного наследования)
 */
#ifndef COMBINED_PIECE_H
#define COMBINED_PIECE_H

#include "Lab3Export.h"

/**
 * @class CombinedPiece
 * @brief Интерфейс фигуры, способной ходить по прямой и по диагонали
 *
 * Используется в множественном наследовании (например, @ref Queen).
 */
class LAB3_API CombinedPiece {
public:
    virtual ~CombinedPiece() = default;

    virtual bool canSlideStraight() const = 0;
    virtual bool canSlideDiagonal() const = 0;
    virtual const char* getMovementType() const { return "combined"; }
};

#endif // COMBINED_PIECE_H
