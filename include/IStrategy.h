#pragma once

#include "Board.h"

/*--------------------------------------------------------------
 Абстрактная стратегия выбора хода.
 Не знает, кто её вызывает; получает поле и свой маркер.
--------------------------------------------------------------*/
class IStrategy
{
public:
    virtual ~IStrategy() = default;

    // Выбрать ход для маркера iMe на поле iBoard.
    virtual Move ChooseMove(const Board& iBoard, Cell iMe) const = 0;
};