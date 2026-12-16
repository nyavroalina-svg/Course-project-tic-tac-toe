#pragma once

#include "IStrategy.h"

#include <random>

/*--------------------------------------------------------------
 Средний уровень: эвристика.
 Порядок: выиграть -> заблокировать -> центр -> случайно.
--------------------------------------------------------------*/
class MediumStrategy : public IStrategy
{
public:
    MediumStrategy() = default;

    Move ChooseMove(const Board& iBoard, Cell iMe) const override;

private:
    Move ChooseRandomMove(const Board& iBoard) const;

    static std::mt19937 _rng;
};