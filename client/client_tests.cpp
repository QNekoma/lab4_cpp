/**
 * @file client_tests.cpp
 * @brief Общий клиентский код — тесты лаб. №3, используемые обеими программами
 */
#include "client_tests.h"

#include "Bishop.h"
#include "ChessPiece.h"
#include "SlidingPiece.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

static int testsPassed = 0;
static int testsFailed = 0;

#define ASSERT(cond, msg)                          \
    do {                                           \
        if (cond) {                                \
            ++testsPassed;                         \
            std::cout << "[OK] " << msg << '\n';   \
        } else {                                   \
            ++testsFailed;                         \
            std::cerr << "[FAIL] " << msg << '\n'; \
        }                                          \
    } while (0)

static void testStaticCounters() {
    Rook rw(Color::White, 0, 0, "rw");
    Rook rb(Color::Black, 7, 7, "rb");
    ASSERT(ChessPiece::whiteCount == 1, "one white piece");
    ASSERT(ChessPiece::blackCount == 1, "one black piece");
}

static void testPolymorphism(const std::vector<ChessPiece*>& board) {
    for (ChessPiece* p : board) {
        char sym = p->getSymbol();
        ASSERT(sym != '\0', "polymorphic getSymbol");
        std::string name = p->getPieceName();
        ASSERT(!name.empty(), "polymorphic getPieceName");
    }
}

static void testMoves() {
    std::vector<std::unique_ptr<ChessPiece>> owned;
    std::vector<ChessPiece*> board;

    owned.push_back(std::make_unique<Rook>(Color::White, 0, 0, "rook"));
    owned.push_back(std::make_unique<Bishop>(Color::White, 2, 0, "bishop"));
    owned.push_back(std::make_unique<Knight>(Color::White, 1, 0, "knight"));
    owned.push_back(std::make_unique<Queen>(Color::White, 3, 3, "queen"));
    owned.push_back(std::make_unique<King>(Color::White, 4, 4, "king"));

    for (auto& p : owned) {
        board.push_back(p.get());
    }

    for (ChessPiece* p : board) {
        if (auto* slide = dynamic_cast<SlidingPiece*>(p)) {
            slide->setBoardContext(&board);
        }
    }

    auto* rook = dynamic_cast<Rook*>(board[0]);
    ASSERT(rook && rook->canMoveTo(0, 4), "rook vertical move");
    ASSERT(rook && !rook->canMoveTo(1, 1), "rook no diagonal");

    auto* bishop = dynamic_cast<Bishop*>(board[1]);
    ASSERT(bishop && bishop->canMoveTo(5, 3), "bishop diagonal");
    ASSERT(bishop && !bishop->canMoveTo(3, 0), "bishop no straight");

    auto* knight = dynamic_cast<Knight*>(board[2]);
    ASSERT(knight && knight->canMoveTo(2, 2), "knight L-move");
    ASSERT(knight && !knight->canMoveTo(2, 1), "knight invalid");

    auto* queen = dynamic_cast<Queen*>(board[3]);
    ASSERT(queen && queen->canMoveTo(4, 4), "queen diagonal");
    ASSERT(queen && queen->canMoveTo(3, 0), "queen straight");
    CombinedPiece* combined = queen;
    ASSERT(combined->canSlideStraight() && combined->canSlideDiagonal(),
           "queen multiple inheritance CombinedPiece");

    auto* king = dynamic_cast<King*>(board[4]);
    ASSERT(king && king->canMoveTo(5, 4), "king one step");
    ASSERT(king && !king->canMoveTo(6, 4), "king too far");
}

static void testCopyAssign() {
    Queen original(Color::White, 3, 3, "original");
    Queen copy(original);

    ASSERT(copy.getX() == original.getX() && copy.getY() == original.getY(),
           "copy constructor position");
    ASSERT(copy.getName() == original.getName(), "copy constructor name");

    copy.moveTo(5, 5);
    ASSERT(original.getX() == 3 && original.getY() == 3,
           "copies are independent after move on copy");

    Queen assigned(Color::Black, 0, 0, "tmp");
    assigned = original;
    ASSERT(assigned.getX() == 3 && assigned.getName() == "original",
           "assignment operator");
    assigned.moveTo(1, 1);
    ASSERT(original.getX() == 3, "assignment independence");
}

static void testValidateBoard() {
    std::vector<std::unique_ptr<ChessPiece>> owned;
    std::vector<ChessPiece*> board;

    owned.push_back(std::make_unique<King>(Color::White, 4, 0, "wk"));
    owned.push_back(std::make_unique<King>(Color::Black, 4, 7, "bk"));
    for (auto& p : owned) {
        board.push_back(p.get());
    }
    ASSERT(ChessPiece::validateBoardState(board), "valid: one king per color");

    owned.push_back(std::make_unique<King>(Color::White, 3, 0, "wk2"));
    board.push_back(owned.back().get());
    ASSERT(!ChessPiece::validateBoardState(board), "invalid: two white kings");
}

static void testExceptions() {
    bool caught = false;
    try {
        Rook bad(Color::White, 9, 0, "bad");
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    ASSERT(caught, "exception on off-board construction");

    Rook r(Color::White, 0, 0, "r");
    caught = false;
    try {
        r.moveTo(5, 5);
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    ASSERT(caught, "exception on illegal move");
}

static void testJumpingDefault() {
    Knight k(Color::White, 4, 4, "horse");
    std::string name = k.getPieceName();
    ASSERT(name.find("jumping") != std::string::npos,
           "JumpingPiece default getPieceName override");
}

int runClientTests(const char* linkMode) {
    std::cout << "=== Lab 4: Chess library (" << linkMode << ") ===\n\n";

    ChessPiece::resetCounters();
    testStaticCounters();

    std::vector<std::unique_ptr<ChessPiece>> storage;
    std::vector<ChessPiece*> board;

    storage.push_back(std::make_unique<Rook>(Color::White, 0, 0, "R1"));
    storage.push_back(std::make_unique<Bishop>(Color::White, 2, 0, "B1"));
    storage.push_back(std::make_unique<Knight>(Color::White, 1, 2, "N1"));
    storage.push_back(std::make_unique<Queen>(Color::White, 3, 0, "Q1"));
    storage.push_back(std::make_unique<King>(Color::White, 4, 0, "K1"));
    storage.push_back(std::make_unique<Pawn>(Color::White, 0, 1, "P1"));
    storage.push_back(std::make_unique<Rook>(Color::Black, 0, 7, "r1"));
    storage.push_back(std::make_unique<King>(Color::Black, 4, 7, "k1"));

    for (auto& p : storage) {
        board.push_back(p.get());
    }

    testPolymorphism(board);
    testMoves();
    testCopyAssign();
    testValidateBoard();
    testExceptions();
    testJumpingDefault();

    std::cout << "\n--- Board (polymorphic symbols) ---\n";
    for (ChessPiece* p : board) {
        std::cout << p->getPieceName() << " @(" << p->getX() << ',' << p->getY()
                  << ") symbol='" << p->getSymbol() << "'\n";
    }

    std::cout << "\nWhite pieces created (live): " << ChessPiece::whiteCount
              << ", Black: " << ChessPiece::blackCount << '\n';
    std::cout << "\nResults: " << testsPassed << " passed, " << testsFailed
              << " failed\n";

    return testsFailed > 0 ? 1 : 0;
}
