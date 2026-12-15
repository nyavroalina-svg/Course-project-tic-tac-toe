#include "HumanPlayer.h"
#include <iostream>
#include <limits>

//--------------------------------------------------------------
//                      Конструктор
//--------------------------------------------------------------
HumanPlayer::HumanPlayer(Cell iMark, const std::string& iName)
    : IPlayer(iMark, iName)
{
}
//--------------------------------------------------------------
//                      Выбор хода
//--------------------------------------------------------------
Move HumanPlayer::ChooseMove(const Board& iBoard) const
{
    iBoard.Print();
    std::cout << "Ходит " << _name << " (" << static_cast<char>(_mark) << ").\n";
    return ReadValidMove(iBoard);
}

//--------------------------------------------------------------
//              Чтение и валидация координат
//--------------------------------------------------------------
Move HumanPlayer::ReadValidMove(const Board& iBoard) const
{
    while (true) {
        std::cout << "Введите строку и столбец (0..2): ";

        int row = -1;
        int col = -1;

        //При неудачном вводе очищаем поток, просим повторить попытку
        if (!(std::cin >> row >> col)) {
            std::cin.clear(); //сброс флагов ошибки
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //выбросить мусор до конца строки
            std::cout << "Ошибка: нужно ввести два числа.\n";
            continue;
        }

        //Проверка границ
        if (row < 0 || row >= Board::SIZE || col < 0 || col >= Board::SIZE) {
            std::cout << "Ошибка: координаты вне поля 0.." << (Board::SIZE - 1) << ".\n";
            continue;
        }

        //Проверка занятости
        if (iBoard.At(row, col) != Cell::Empty) {
            std::cout << "Ошибка: клетка уже занята.\n";
            continue;
        }
        //Ход корректен 
        return Move{row, col};
    }
}