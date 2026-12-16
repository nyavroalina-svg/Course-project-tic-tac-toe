#pragma once
#include <array>
#include <vector>
#include <utility>

//Клетка поля.
enum class Cell : char {
    Empty = '.',
    X = 'X',
    O = 'O'
};

//Ход - пара координат (строка, столбец).
using Move = std::pair<int, int>;

/*--------------------------------------------------------------
   Класс игрового поля

   Отвечает только за состояние поля и правила на нём.
   Ничего не знает об игроках и выводе меню.
  --------------------------------------------------------------*/
class Board {
public:

    static constexpr int SIZE = 3;

    Board();

    /*Изменение состояния: сделать ход.
      Возвращает false, если ход невозможен:
        - координаты вне поля
        - клетка уже занята*/
    bool MakeMove(int iRow, int iCol, Cell iMark);

    //Сброс поля в начальное состояние(все клетки пустые)
    void Reset();

    //Чтение состояния: клетка по координатам
    Cell GetAt(int iRow, int iCol) const;

    //Проверка на отсутствие пустых клеток
    bool IsFull() const;

    //Возвращает Cell::Empty, если победителя нет
    Cell GetWinner() const;

    //Список всех свободных клеток - нужен ИИ для перебора
    std::vector<Move> GetAvailableMoves() const;

    void UndoMove(int iRow, int iCol);

    //Печатает поле с координатами строк/столбцов
    void Print() const;

private:
    //Игровое поле 3x3
    std::array<std::array<Cell, SIZE>, SIZE> _grid;
};