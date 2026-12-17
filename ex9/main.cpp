#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;

    void initBoard() {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
        currentPlayer = 1;
    }

    char getMark(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    void drawBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl;
        cout << endl;
        cout << "   |   |   " << endl;
        cout << " " << board[0] << " | " << board[1] << " | " << board[2] << endl;
        cout << "   |   |   " << endl;
        cout << "-----------" << endl;
        cout << "   |   |   " << endl;
        cout << " " << board[3] << " | " << board[4] << " | " << board[5] << endl;
        cout << "   |   |   " << endl;
        cout << "-----------" << endl;
        cout << "   |   |   " << endl;
        cout << " " << board[6] << " | " << board[7] << " | " << board[8] << endl;
        cout << "   |   |   " << endl;
        cout << endl;
    }

    bool isValidMove(int choice) const {
        if (choice < 1 || choice > 9) {
            return false;
        }
        int index = choice - 1;
        return board[index] != 'X' && board[index] != 'O';
    }

    bool checkWin() const {
        const int winPatterns[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // 橫排
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // 直排
            {0, 4, 8}, {2, 4, 6}             // 對角線
        };

        for (int i = 0; i < 8; ++i) {
            int a = winPatterns[i][0];
            int b = winPatterns[i][1];
            int c = winPatterns[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return true;
            }
        }
        return false;
    }

    bool checkDraw() const {
        for (int i = 0; i < 9; ++i) {
            if (board[i] != 'X' && board[i] != 'O') {
                return false;
            }
        }
        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

public:
    TicTacToe() {
        initBoard();
    }

    void run() {
        int choice = 0;

        while (true) {
            drawBoard();
            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字：";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            if (!isValidMove(choice)) {
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            board[choice - 1] = getMark(currentPlayer);

            if (checkWin()) {
                drawBoard();
                cout << "==>Player " << currentPlayer << " win" << endl;
                break;
            }

            if (checkDraw()) {
                drawBoard();
                cout << "==>Game draw" << endl;
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}
