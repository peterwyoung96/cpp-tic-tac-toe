#include <iostream>
#include <array>
#include <limits>

class TicTacToe
{
public:
    TicTacToe()
    {
        board.fill(' ');
        currentPlayer = 'X';
        gameOver = false;
    }

    void run()
    {
        while (!gameOver)
        {
            printBoard();
            playerMove();
            checkGameState();
            switchPlayer();
        }

        printBoard();
        announceResult();
    }

private:

    std::array<char, 9> board;
    char currentPlayer;
    bool gameOver;
    char winner = ' ';

    void printBoard()
    {
        std::cout << "\n";
        for (int i = 0; i < 9; i++) 
        {
            if (board[i] == ' ')
                std::cout << i + 1;
            else
                std::cout << board[i];

            if ((i + 1) % 3 == 0) {
                std::cout << "\n";
                if (i < 6) std::cout << "-----\n";
            } else {
                std::cout << " | ";
            }
        }
        std::cout << "\n";
    }

    void playerMove()
    {
        int move;
        while (true) {
            std::cout << "Player " << currentPlayer << ", enter move (1-9): ";
            std::cin >> move;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Try again.\n";
                continue;
            }

            if (move < 1 || move > 9) {
                std::cout << "Out of range. Choose 1-9.\n";
                continue;
            }

            if (board[move - 1] != ' ') {
                std::cout << "Cell already taken.\n";
                continue;
            }

            board[move - 1] = currentPlayer;
            break;
        }
    }

    void switchPlayer() 
    {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    void checkGameState() 
    {
        const int winPatterns[8][3] = {
            {0,1,2},{3,4,5},{6,7,8},
            {0,3,6},{1,4,7},{2,5,8},
            {0,4,8},{2,4,6}
        };

        for (auto& p : winPatterns) {
            if (board[p[0]] != ' ' &&
                board[p[0]] == board[p[1]] &&
                board[p[1]] == board[p[2]]) {
                winner = board[p[0]];
                gameOver = true;
                return;
            }
        }

        // check draw
        bool full = true;
        for (char c : board) {
            if (c == ' ') {
                full = false;
                break;
            }
        }

        if (full) {
            gameOver = true;
        }
    }

    void announceResult() {
        if (winner != ' ') {
            std::cout << "Player " << winner << " wins!\n";
        } else {
            std::cout << "It's a draw!\n";
        }
    }
};


int main()
{
    TicTacToe game;
    game.run();
    return 0;
}