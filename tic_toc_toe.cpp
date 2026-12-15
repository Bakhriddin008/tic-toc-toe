#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>

#include <array>
#include <string>

class TicTacToe {
public:
    TicTacToe()
        : window(360, 390, "Tic-Tac-Toe"), currentPlayer('X') {
        board.fill(' ');

        for (int i = 0; i < 9; ++i) {
            int row = i / 3;
            int col = i % 3;

            buttons[i] = new Fl_Button(col * 120 + 10, row * 120 + 10, 100, 100);
            buttons[i]->labelsize(36);
            buttons[i]->callback(buttonCallback, this);
        }

        window.end();
    }

    void show() {
        window.show();
    }

    int run() {
        return Fl::run();
    }

private:
    Fl_Window window;
    std::array<Fl_Button*, 9> buttons{};
    std::array<char, 9> board{};
    char currentPlayer;

    static void buttonCallback(Fl_Widget* widget, void* data) {
        auto* game = static_cast<TicTacToe*>(data);
        auto* button = static_cast<Fl_Button*>(widget);
        game->handleClick(button);
    }

    void handleClick(Fl_Button* clickedButton) {
        int index = -1;
        for (int i = 0; i < 9; ++i) {
            if (buttons[i] == clickedButton) {
                index = i;
                break;
            }
        }

        if (index == -1 || board[index] != ' ') {
            return;
        }

        board[index] = currentPlayer;
        std::string label(1, currentPlayer);
        buttons[index]->copy_label(label.c_str());

        if (checkWinner()) {
            std::string msg = "Player ";
            msg += currentPlayer;
            msg += " won!";
            fl_message("%s", msg.c_str());
            resetGame();
        } else if (isDraw()) {
            fl_message("It's a draw!");
            resetGame();
        } else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    bool checkWinner() const {
        static const int combos[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Gorizontal
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Vertikal
            {0, 4, 8}, {2, 4, 6}             // Diagonal
        };

        for (const auto& combo : combos) {
            if (board[combo[0]] != ' ' &&
                board[combo[0]] == board[combo[1]] &&
                board[combo[1]] == board[combo[2]]) {
                return true;
            }
        }
        return false;
    }

    bool isDraw() const {
        for (char cell : board) {
            if (cell == ' ') {
                return false;
            }
        }
        return true;
    }

    void resetGame() {
        currentPlayer = 'X';
        board.fill(' ');

        for (auto* button : buttons) {
            button->copy_label("");
        }
    }
};

int main() {
    TicTacToe game;
    game.show();
    return game.run();
}
//  Kod joylashgan papkaga o‘ting:
// cd "/c/Users/Probook/Desktop/Cyber uneversity 2026/dastulrash/Dasturlash1.cpp"
// 3. Kompilyatsiya qiling:
// g++ tic_toc_toe.cpp -o tic_toc_toe.exe $(fltk-config --cxxflags --ldflags)
// 4. Ishga tushiring:
// ./tic_toc_toe.exe