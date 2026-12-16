#pragma once
#include "IPlayer.h"
#include "IStrategy.h"
#include <memory>

/*--------------------------------------------------------------
   Игрок-компьютер

   Наследник IPlayer. Делегирует выбор хода стратегии.
  --------------------------------------------------------------*/
class AIPlayer : public IPlayer {
public:
    //Конструктор: маркер, имя и стратегия.
    AIPlayer(Cell iMark, const std::string& iName,
             std::unique_ptr<IStrategy> ipStrategy);

    //Переопределяем выбор хода
    Move ChooseMove(const Board& iBoard) const override;

private:
    //Стратегия выбора хода (владеем через unique_ptr)
    std::unique_ptr<IStrategy> _pStrategy;
};