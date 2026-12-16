#include "AIPlayer.h"

//--------------------------------------------------------------
//   Конструктор.
//--------------------------------------------------------------
AIPlayer::AIPlayer(Cell iMark, const std::string& iName,
                   std::unique_ptr<IStrategy> ipStrategy)
    : IPlayer(iMark, iName)
    , _pStrategy(std::move(ipStrategy))
{
}

//--------------------------------------------------------------
//   Делегируем выбор хода стратегии.
//--------------------------------------------------------------
Move AIPlayer::ChooseMove(const Board& iBoard) const
{
    return _pStrategy->ChooseMove(iBoard, _mark);
}