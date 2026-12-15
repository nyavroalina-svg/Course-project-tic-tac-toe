#include "Game.h"
#include "HumanPlayer.h"
#include "AIPlayer.h"
#include <iostream>
#include <limits>
#include <string>

//--------------------------------------------------------------
//                       Конструктор
//--------------------------------------------------------------
Game::Game()
    : _board()
    , _pPlayerX(nullptr)
    , _pPlayerO(nullptr)
    , _scoreX(0)
    , _scoreO(0)
{
}

//--------------------------------------------------------------
//            Точка входа: меню + цикл раундов
//--------------------------------------------------------------
void Game::Run()
{
    while (true) {
        if (ShowMainMenu()) {
            std::cout << "Выход. Спасибо за игру!\n";
            return;
        }

        SetupPlayers();

        //Играем раунды, пока пользователь не решит выйти в меню.
        while (true) {
            const Cell winner = PlayRound();
            if (winner == Cell::X) {
                ++_scoreX;
            } else if (winner == Cell::O) {
                ++_scoreO;
            }
            PrintScore();

            std::cout << "1 - сыграть ещё раунд, 0 - вернуться в меню: ";
            const int choice = ReadInt("", 0, 1);
            if (choice == 0) {
                break;
            }
        }
    }
}

//--------------------------------------------------------------
//                   Главное меню
//--------------------------------------------------------------
bool Game::ShowMainMenu() const
{
    std::cout << "\n==============================\n";
    std::cout << "     КРЕСТИКИ-НОЛИКИ\n";
    std::cout << "==============================\n";
    std::cout << "1 - Играть\n";
    std::cout << "0 - Выйти\n";

    const int choice = ReadInt("Выбор: ", 0, 1);
    return (choice == 0);
}

//--------------------------------------------------------------
//           Настройка игроков под выбранный режим
//--------------------------------------------------------------
void Game::SetupPlayers()
{
    std::cout << "\nВыберите режим:\n";
    std::cout << "1 - Человек против человека\n";
    std::cout << "2 - Человек против компьютера\n";

    const int modeChoice = ReadInt("Режим: ", 1, 2);
    const Mode mode = (modeChoice == 1) ? Mode::PlayerVsPlayer : Mode::PlayerVsAI;

    //Сброс счёта при старте новой серии.
    _scoreX = 0;
    _scoreO = 0;

    if (mode == Mode::PlayerVsPlayer) {
        _pPlayerX = std::make_unique<HumanPlayer>(Cell::X, "Игрок 1");
        _pPlayerO = std::make_unique<HumanPlayer>(Cell::O, "Игрок 2");
        return;
    }

    //Режим PvE: выбираем уровень сложности
    std::cout << "\nВыберите уровень сложности:\n";
    std::cout << "1 - Лёгкий\n";
    std::cout << "2 - Средний\n";
    std::cout << "3 - Сложный\n";

    const int diffChoice = ReadInt("Сложность: ", 1, 3);

    AIPlayer::Difficulty difficulty = AIPlayer::Difficulty::Easy;
    if (diffChoice == 2) {
        difficulty = AIPlayer::Difficulty::Medium;
    } else if (diffChoice == 3) {
        difficulty = AIPlayer::Difficulty::Hard;
    }

    _pPlayerX = std::make_unique<HumanPlayer>(Cell::X, "Человек");
    _pPlayerO = std::make_unique<AIPlayer>(Cell::O, "Компьютер", difficulty);
}

//--------------------------------------------------------------
//       Чтение целого числа в диапазоне [iMin, iMax]
//--------------------------------------------------------------
int Game::ReadInt(const std::string& iPrompt, int iMin, int iMax) const
{
    while (true) {
        if (!iPrompt.empty()) {
            std::cout << iPrompt;
        }

        int value = 0;
        if (!(std::cin >> value)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: нужно ввести число.\n";
            continue;
        }

        if (value < iMin || value > iMax) {
            std::cout << "Ошибка: допустимо от " << iMin << " до " << iMax << ".\n";
            continue;
        }
        return value;
    }
}

//--------------------------------------------------------------
//                     Один раунд
//--------------------------------------------------------------
Cell Game::PlayRound()
{
    _board.Reset();

    //Начинает всегда X
    IPlayer* pCurrent = _pPlayerX.get();

    while (true) {
        const Move move = pCurrent->ChooseMove(_board);
        _board.MakeMove(move.first, move.second, pCurrent->GetMark());

        const Cell winner = _board.GetWinner();
        if (winner != Cell::Empty) {
            _board.Print();
            std::cout << "Победил " << pCurrent->GetName() << "!\n";
            return winner;
        }
        if (_board.IsFull()) {
            _board.Print();
            std::cout << "Ничья!\n";
            return Cell::Empty;
        }

        //Меняем игрока.
        pCurrent = (pCurrent == _pPlayerX.get())
                   ? _pPlayerO.get()
                   : _pPlayerX.get();
    }
}

//--------------------------------------------------------------
//                     Печать счёта
//--------------------------------------------------------------
void Game::PrintScore() const
{
    std::cout << "\n--- Счёт ---\n";
    std::cout << _pPlayerX->GetName() << " (X): " << _scoreX << '\n';
    std::cout << _pPlayerO->GetName() << " (O): " << _scoreO << '\n';
    std::cout << "------------\n\n";
}