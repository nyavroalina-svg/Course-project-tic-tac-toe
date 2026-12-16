#pragma once

#include "IStrategy.h"

#include <random>

/*--------------------------------------------------------------
 Лёгкий уровень: случайный ход.
--------------------------------------------------------------*/
class EasyStrategy : public IStrategy
{
public:
    EasyStrategy() = default;

    Move ChooseMove(const Board& iBoard, Cell iMe) const override;

private:
    static std::mt19937 _rng;
};