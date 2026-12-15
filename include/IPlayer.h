#pragma once
#include "Board.h"
#include <string>

//--------------------------------------------------------------
// Интерфейс игрока
//--------------------------------------------------------------
class IPlayer {
public:
    //Конструктор: запоминаем маркер игрока (X или O) и имя для вывода
    IPlayer(Cell iMark, const std::string& iName);

    virtual ~IPlayer() = default;

    Cell GetMark() const;
    const std::string& GetName() const;

    virtual Move ChooseMove(const Board& iBoard) const = 0;

protected:
    //Маркер игрока и имя
    Cell _mark;
    std::string _name;
};