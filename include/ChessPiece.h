/**
 * @file ChessPiece.h
 * @brief Абстрактный базовый класс шахматной фигуры
 */
#ifndef CHESS_PIECE_H
#define CHESS_PIECE_H

#include "Color.h"
#include "Lab3Export.h"
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @class ChessPiece
 * @brief Абстрактная шахматная фигура с позицией и цветом
 */
class LAB3_API ChessPiece {
public:
    ChessPiece(Color color, int x, int y, const std::string& name);
    ChessPiece(const ChessPiece& other);
    ChessPiece& operator=(const ChessPiece& other);
    virtual ~ChessPiece();

    virtual bool canMoveTo(int x, int y) const = 0;
    virtual char getSymbol() const = 0;
    virtual std::string getPieceName() const { return m_name; }
    virtual void moveTo(int x, int y);

    Color getColor() const { return m_color; }
    int getX() const { return m_x; }
    int getY() const { return m_y; }
    const std::string& getName() const { return m_name; }

    static int whiteCount;
    static int blackCount;

    static void resetCounters();
    static bool validateBoardState(const std::vector<ChessPiece*>& board);

protected:
    static bool isOnBoard(int x, int y);
    static bool isClearPath(int fromX, int fromY, int toX, int toY,
                            const std::vector<ChessPiece*>& board);

    Color m_color;
    int m_x;
    int m_y;
    std::string m_name;
};

#endif // CHESS_PIECE_H
