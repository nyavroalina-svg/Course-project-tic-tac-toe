#include "AIPlayer.h"
#include <vector>

//--------------------------------------------------------------
//   Определение статического генератора случайных чисел
//--------------------------------------------------------------
std::mt19937 AIPlayer::_rng{ std::random_device{}() };

//--------------------------------------------------------------
//                     Конструктор
//--------------------------------------------------------------
AIPlayer::AIPlayer(Cell iMark, const std::string& iName, Difficulty iDifficulty)
    : IPlayer(iMark, iName)
    , _difficulty(iDifficulty)
{
}

//--------------------------------------------------------------
//                     Выбор хода
//--------------------------------------------------------------
Move AIPlayer::ChooseMove(const Board& iBoard) const
{
    //Получаем список свободных клеток.
    const std::vector<Move> moves = iBoard.GetAvailableMoves();

    //Защита от вызова на заполненном поле:
    //возвращаем {-1,-1} как признак "хода нет".
    //Game обязан проверять IsFull() до вызова ChooseMove.
    if (moves.empty()) {
        return Move{-1, -1};
    }

    switch (_difficulty) {
        case Difficulty::Easy:
            return ChooseRandomMove(iBoard);
        case Difficulty::Medium:
            return ChooseRandomMove(iBoard);   //TODO: эвристика
        case Difficulty::Hard:
            return ChooseRandomMove(iBoard);   //TODO: minimax
    }
    return ChooseRandomMove(iBoard);
}

//--------------------------------------------------------------
//              Случайный ход из свободных клеток
//--------------------------------------------------------------
Move AIPlayer::ChooseRandomMove(const Board& iBoard) const
{
    const std::vector<Move> moves = iBoard.GetAvailableMoves();

    //uniform_int_distribution - равномерное распределение
    //на отрезке [0, moves.size() - 1].
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);

    const std::size_t index = dist(_rng);
    return moves[index];
}