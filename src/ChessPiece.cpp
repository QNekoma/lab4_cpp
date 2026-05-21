#include "ChessPiece.h"
#include "King.h"
#include <algorithm>
#include <cmath>

int ChessPiece::whiteCount = 0;
int ChessPiece::blackCount = 0;

ChessPiece::ChessPiece(Color color, int x, int y, const std::string& name)
    : m_color(color), m_x(x), m_y(y), m_name(name) {
    if (!isOnBoard(x, y)) {
        throw std::invalid_argument("Initial position is off the board");
    }
    if (color == Color::White) {
        ++whiteCount;
    } else {
        ++blackCount;
    }
}

ChessPiece::ChessPiece(const ChessPiece& other)
    : m_color(other.m_color), m_x(other.m_x), m_y(other.m_y), m_name(other.m_name) {
    if (m_color == Color::White) {
        ++whiteCount;
    } else {
        ++blackCount;
    }
}

ChessPiece& ChessPiece::operator=(const ChessPiece& other) {
    if (this != &other) {
        m_color = other.m_color;
        m_x = other.m_x;
        m_y = other.m_y;
        m_name = other.m_name;
    }
    return *this;
}

ChessPiece::~ChessPiece() {
    if (m_color == Color::White) {
        --whiteCount;
    } else {
        --blackCount;
    }
}

void ChessPiece::moveTo(int x, int y) {
    if (!canMoveTo(x, y)) {
        throw std::invalid_argument("Illegal move for " + m_name);
    }
    m_x = x;
    m_y = y;
}

void ChessPiece::resetCounters() {
    whiteCount = 0;
    blackCount = 0;
}

bool ChessPiece::isOnBoard(int x, int y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

bool ChessPiece::isClearPath(int fromX, int fromY, int toX, int toY,
                              const std::vector<ChessPiece*>& board) {
    int dx = (toX > fromX) ? 1 : (toX < fromX ? -1 : 0);
    int dy = (toY > fromY) ? 1 : (toY < fromY ? -1 : 0);
    int cx = fromX + dx;
    int cy = fromY + dy;

    while (cx != toX || cy != toY) {
        for (const ChessPiece* p : board) {
            if (p && p->getX() == cx && p->getY() == cy) {
                return false;
            }
        }
        cx += dx;
        cy += dy;
    }
    return true;
}

bool ChessPiece::validateBoardState(const std::vector<ChessPiece*>& board) {
    int whiteKings = 0;
    int blackKings = 0;

    for (ChessPiece* p : board) {
        if (!p) {
            continue;
        }
        if (!isOnBoard(p->getX(), p->getY())) {
            return false;
        }
        const King* king = dynamic_cast<const King*>(p);
        if (king) {
            if (p->getColor() == Color::White) {
                ++whiteKings;
            } else {
                ++blackKings;
            }
        }
    }
    return whiteKings <= 1 && blackKings <= 1;
}
