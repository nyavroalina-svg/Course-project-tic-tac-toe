#pragma once

#include "Board.h"
#include "IPlayer.h"

#include <memory>
#include <string>

/*--------------------------------------------------------------
   Игра "Крестики-нолики"

   Управляет меню, созданием игроков, раундами и счётом.
   Работает с игроками только через IPlayer - не знает,
   человек это или компьютер.
  --------------------------------------------------------------*/
class Game {
public:
    //Режим игры.
    enum class Mode {
        PlayerVsPlayer, //человек против человека
        PlayerVsAI      //человек против компьютера
    };

    //Конструктор: создаёт пустую игру
    Game();

    //Точка входа: меню + цикл раундов.
    void Run();

private:
    //Показать главное меню. Возвращает true, если пользователь хочет выйти
    bool ShowMainMenu() const;

    //Спросить режим игры и уровень сложности ИИ, создать соответствующих игроков
    void SetupPlayers();

    //Спросить у пользователя целое число в диапазоне [iMin, iMax]
    //Повторяет запрос, пока не получит корректный ввод
    int ReadInt(const std::string& iPrompt, int iMin, int iMax) const;

    //Спросить у пользователя непустую строку (имя игрока)
    std::string ReadName(const std::string& iPrompt) const;

    //Один раунд: чередование ходов до победы или ничьей
    //Возвращает маркер победителя или Cell::Empty при ничьей
    Cell PlayRound();

    //Печать текущего счёта
    void PrintScore() const;

    //Поле, на котором идёт игра
    Board _board;

    //Игроки. Через виртуальный деструктор IPlayer.
    std::unique_ptr<IPlayer> _pPlayerX;
    std::unique_ptr<IPlayer> _pPlayerO;

    //Счёт по раундам
    int _scoreX;
    int _scoreO;
};