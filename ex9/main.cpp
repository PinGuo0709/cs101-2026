#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;

    // 印出標題與棋盤
    void printBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X)  -  Player 2 (O)" << endl;
        cout << endl;

        cout << "     █     █     " << endl;
        cout << "  " << board[0] << "  █  " << board[1] << "  █  " << board[2] << "  " << endl;
        cout << "     █     █     " << endl;
        cout << "█████████████████" << endl;
        cout << "     █     █     " << endl;
        cout << "  " << board[3] << "  █  " << board[4] << "  █  " << board[5] << "  " << endl;
        cout << "     █     █     " << endl;
        cout << "█████████████████" << endl;
        cout << "     █     █     " << endl;
        cout << "  " << board[6] << "  █  " << board[7] << "  █  " << board[8] << "  " << endl;
        cout << "     █     █     " << endl;
        cout << endl;
    }

    // 檢查輸入是否合法（1~9 且該格尚未被下過）
    bool isValidMove(int choice) const {
        if (choice < 1 || choice > 9) {
            return false;
        }
        if (board[choice - 1] == 'X' || board[choice - 1] == 'O') {
            return false;
        }
        return true;
    }

    // 檢查遊戲狀態：1 = 有人獲勝, 0 = 和局, -1 = 遊戲繼續
    int checkStatus() const {
        const int winPatterns[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // 橫排
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // 直排
            {0, 4, 8}, {2, 4, 6}             // 斜線
        };

        for (int i = 0; i < 8; i++) {
            int a = winPatterns[i][0];
            int b = winPatterns[i][1];
            int c = winPatterns[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return 1;
            }
        }

        // 檢查是否還有空格
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                return -1;
            }
        }

        return 0; // 全部填滿且無人獲勝 -> 和局
    }

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = '1' + i;
        }
        currentPlayer = 1;
    }

    void run() {
        int status = -1;
        int choice;

        while (status == -1) {
            printBoard();

            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字：";
            if (!(cin >> choice)) {
                // 處理非數字輸入，避免無窮迴圈
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            if (!isValidMove(choice)) {
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            // 標記棋盤
            board[choice - 1] = (currentPlayer == 1) ? 'X' : 'O';

            // 檢查勝負
            status = checkStatus();
            if (status == -1) {
                currentPlayer = (currentPlayer == 1) ? 2 : 1;
            }
        }

        // 印出最終棋盤與結果
        printBoard();
        if (status == 1) {
            cout << "==>Player " << currentPlayer << " win" << endl;
        } else {
            cout << "==>Game draw" << endl;
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}
