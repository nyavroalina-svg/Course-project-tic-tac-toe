#include "MediumStrategy.h"

#include <vector>

//--------------------------------------------------------------
//   Определение статического генератора случайных чисел.
//--------------------------------------------------------------
std::mt19937 MediumStrategy::_rng{ std::random_device{}() };

//--------------------------------------------------------------
//   Эвристический выбор хода.
//--------------------------------------------------------------
Move MediumStrategy::ChooseMove(const Board& iBoard, Cell iMe) const
{
    const std::vector<Move> moves = iBoard.GetAvailableMoves();
    if (moves.empty()) {
        return Move{ -1, -1 };
    }

    const Cell opp = (iMe == Cell::X) ? Cell::O : Cell::X;

    // 1. Могу выиграть прямо сейчас?
    for (const Move& move : moves) {
        Board copy = iBoard;
        copy.MakeMove(move.first, move.second, iMe);
        if (copy.GetWinner() == iMe) {
            return move;
        }
    }

    // 2. Соперник выиграет следующим ходом? - блокируем.
    for (const Move& move : moves) {
        Board copy = iBoard;
        copy.MakeMove(move.first, move.second, opp);
        if (copy.GetWinner() == opp) {
            return move;
        }
    }

    // 3. Центр свободен - занять (поле 3x3, центр — (1, 1)).
    if (iBoard.GetAt(1, 1) == Cell::Empty) {
        return Move{ 1, 1 };
    }

    // 4. Иначе случайно.
    return ChooseRandomMove(iBoard);
}

//--------------------------------------------------------------
//   Случайный ход из свободных клеток.
//--------------------------------------------------------------
Move MediumStrategy::ChooseRandomMove(const Board& iBoard) const
{
    const std::vector<Move> moves = iBoard.GetAvailableMoves();
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(_rng)];
}