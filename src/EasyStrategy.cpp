#include "EasyStrategy.h"

#include <vector>

//--------------------------------------------------------------
//   Определение статического генератора случайных чисел.
//--------------------------------------------------------------
std::mt19937 EasyStrategy::_rng{ std::random_device{}() };

//--------------------------------------------------------------
//   Случайный ход из свободных клеток.
//--------------------------------------------------------------
Move EasyStrategy::ChooseMove(const Board& iBoard, Cell iMe) const
{
    (void)iMe;   // случайному ходу всё равно, чей маркер

    const std::vector<Move> moves = iBoard.GetAvailableMoves();
    if (moves.empty()) {
        return Move{ -1, -1 };
    }

    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(_rng)];
}