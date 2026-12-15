#pragma once
#include "IPlayer.h"
#include <random>

/*--------------------------------------------------------------
   Игрок-компьютер

   Наследник IPlayer. Уровень сложности задаётся при создании
  --------------------------------------------------------------*/
class AIPlayer : public IPlayer {
public:
    //Уровни сложности ИИ:
    //Easy - случайная свободная клетка
    //Medium - эвристика (выиграть / заблокировать / центр)
    //Hard - minimax
    enum class Difficulty {
        Easy,
        Medium,
        Hard
    };

    //Конструктор: маркер, имя и уровень сложности.
    AIPlayer(Cell iMark, const std::string& iName, Difficulty iDifficulty);

    //Переопределяем выбор хода
    Move ChooseMove(const Board& iBoard) const override;

private:
    //Случайный ход из списка свободных клеток.
    //Используется уровнем Easy.
    Move ChooseRandomMove(const Board& iBoard) const;

    //Уровень сложности
    Difficulty _difficulty;

    //Генератор случайных чисел
    static std::mt19937 _rng;
};