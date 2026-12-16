#include "Board.h"
#include <iostream>
#include <algorithm>

//--------------------------------------------------
//                 Конструктор
//--------------------------------------------------
Board::Board()
{
    Reset();
}

//--------------------------------------------------
//      Сброс поля в начальное состояние
//--------------------------------------------------
void Board::Reset()
{
    for (auto& row : _grid) {
        for (auto& cell : row) {
            cell = Cell::Empty;
        }
    }
}

//--------------------------------------------------
//                   Сделать ход
//--------------------------------------------------
bool Board::MakeMove(int iRow, int iCol, Cell iMark)
{
    //Проверка границ: координаты должны быть внутри поля
    if (iRow < 0 || iRow >= SIZE || iCol < 0 || iCol >= SIZE) {
        return false;
    }
    //Проверка занятости клетки
    if (_grid[iRow][iCol] != Cell::Empty) {
        return false;
    }
    //Ставим метку
    _grid[iRow][iCol] = iMark;
    return true;
}

//--------------------------------------------------
//             Поле заполнено целиком?
//--------------------------------------------------
bool Board::IsFull() const
{
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (_grid[r][c] == Cell::Empty) {
                return false;
            }
        }
    }
    return true;
}

//--------------------------------------------------
//             Определение победителя
//--------------------------------------------------
Cell Board::GetWinner() const
{

    static constexpr int WIN_LINES[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    for (int i = 0; i < 8; ++i) {
        //Координаты трёх клеток текущей линии
        const int r0 = WIN_LINES[i][0][0];
        const int c0 = WIN_LINES[i][0][1];
        const int r1 = WIN_LINES[i][1][0];
        const int c1 = WIN_LINES[i][1][1];
        const int r2 = WIN_LINES[i][2][0];
        const int c2 = WIN_LINES[i][2][1];

        const Cell a = _grid[r0][c0];
        const Cell b = _grid[r1][c1];
        const Cell c = _grid[r2][c2];

        //Проверяем, что клетка не пустая
        if (a != Cell::Empty && a == b && b == c) {
            return a;
        }
    }
    return Cell::Empty;
}

//--------------------------------------------------
//           Список всех свободных клеток
//--------------------------------------------------
std::vector<Move> Board::GetAvailableMoves() const
{
    std::vector<Move> moves;
    //Максимум SIZE*SIZE ходов
    moves.reserve(SIZE * SIZE);

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (_grid[r][c] == Cell::Empty) {
                moves.emplace_back(r, c);
            }
        }
    }
    return moves;
}

//--------------------------------------------------
//                  Печать поля
//--------------------------------------------------
void Board::Print() const
{
    std::cout << "\n   0 1 2\n";
    for (int r = 0; r < SIZE; ++r) {
        std::cout << " " << r << " ";
        for (int c = 0; c < SIZE; ++c) {
            std::cout << static_cast<char>(_grid[r][c]) << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

//--------------------------------------------------
//                 Чтение клетки 
//--------------------------------------------------
Cell Board::GetAt(int iRow, int iCol) const
{
    return _grid[iRow][iCol];
}

void Board::UndoMove(int iRow, int iCol)
{
    if (iRow >= 0 && iRow < SIZE &&
        iCol >= 0 && iCol < SIZE) {
        _grid[iRow][iCol] = Cell::Empty;
    }
}