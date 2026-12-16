
#include "HardStrategy.h"

#include <algorithm>
#include <vector>

//--------------------------------------------------------------
//   Выбор лучшего хода через minimax.
//--------------------------------------------------------------
Move HardStrategy::ChooseMove(const Board& iBoard, Cell iMe) const
{
    const Cell opp = (iMe == Cell::X) ? Cell::O : Cell::X;

    Board copy = iBoard;
    int bestScore = -1000;
    Move bestMove{ -1, -1 };

    const std::vector<Move> moves = copy.GetAvailableMoves();

    if (moves.empty()) {
        return Move{ -1, -1 };
    }

    for (const Move& move : moves) {
        copy.MakeMove(move.first, move.second, iMe);

        const int score = Minimax(
            copy, 0, false, iMe, opp, -1000, 1000
        );

        copy.UndoMove(move.first, move.second);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

//--------------------------------------------------------------
//   Minimax с alpha-beta отсечением.
//--------------------------------------------------------------
int HardStrategy::Minimax(
    Board& ioBoard,
    int iDepth,
    bool iMaximizing,
    Cell iMe,
    Cell iOpp,
    int iAlpha,
    int iBeta
) const
{
    const Cell winner = ioBoard.GetWinner();

    // Победа компьютера.
    if (winner == iMe) {
        return 10 - iDepth;
    }

    // Победа противника.
    if (winner == iOpp) {
        return iDepth - 10;
    }

    // Ничья.
    if (ioBoard.IsFull()) {
        return 0;
    }

    // Ход компьютера: максимизация оценки.
    if (iMaximizing) {
        int best = -1000;

        const std::vector<Move> moves =
            ioBoard.GetAvailableMoves();

        for (const Move& move : moves) {
            ioBoard.MakeMove(
                move.first, move.second, iMe
            );

            best = std::max(
                best,
                Minimax(
                    ioBoard,
                    iDepth + 1,
                    false,
                    iMe,
                    iOpp,
                    iAlpha,
                    iBeta
                )
            );

            // Отмена пробного хода.
            ioBoard.UndoMove(move.first, move.second);

            iAlpha = std::max(iAlpha, best);

            // Альфа-бета отсечение.
            if (iBeta <= iAlpha) {
                break;
            }
        }

        return best;
    }
    else {
        // Ход противника: минимизация оценки.
        int best = 1000;

        const std::vector<Move> moves =
            ioBoard.GetAvailableMoves();

        for (const Move& move : moves) {
            ioBoard.MakeMove(
                move.first, move.second, iOpp
            );

            best = std::min(
                best,
                Minimax(
                    ioBoard,
                    iDepth + 1,
                    true,
                    iMe,
                    iOpp,
                    iAlpha,
                    iBeta
                )
            );

            // Отмена пробного хода.
            ioBoard.UndoMove(move.first, move.second);

            iBeta = std::min(iBeta, best);

            // Альфа-бета отсечение.
            if (iBeta <= iAlpha) {
                break;
            }
        }

        return best;
    }
}
