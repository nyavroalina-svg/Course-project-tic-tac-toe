#pragma once
#include "IPlayer.h"

/*--------------------------------------------------------------
   Игрок-человек

   Реализует ChooseMove через ввод координат с консоли
   с проверкой корректности(границы, занятость клетки)
  --------------------------------------------------------------*/
class HumanPlayer : public IPlayer {
public:

    HumanPlayer(Cell iMark, const std::string& iName); //из базового класса

    //Переопределяем виртуальный метод базового класса
    Move ChooseMove(const Board& iBoard) const override;

private:
    //Читает координаты с консоли и повторяет запрос, пока не получит корректные
    Move ReadValidMove(const Board& iBoard) const;
};