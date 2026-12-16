#pragma once

#include "IStrategy.h"

/*--------------------------------------------------------------
 Сложный уровень: minimax с alpha-beta отсечением.
 Гарантирует непроигрышную игру.
--------------------------------------------------------------*/
class HardStrategy : public IStrategy
{
public:
    HardStrategy() = default;

    Move ChooseMove(const Board& iBoard, Cell iMe) const override;

private:
    int Minimax(Board& ioBoard, int iDepth, bool iMaximizing,
                Cell iMe, Cell iOpp, int iAlpha, int iBeta) const;
};