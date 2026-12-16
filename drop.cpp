#pragma once
#include "Shogi.h"
#include <SFML/Graphics.hpp>
#include"Texture.cpp"
#include <sstream>
#include <cctype>
using namespace std;

const string HAND_PIECES = "plnsgbr";

char handPiece(char player, int type) {
    char piece = HAND_PIECES[type];
    if (player == 'G') piece = char(toupper(piece));
    return piece;
}

int handCount(const Shogi* sh, char player, int type) {
    return player == 'S' ? sh->sentehand[type] : sh->gotehand[type];
}

bool validDrop(const Shogi* sh, int type, int r, int c) {
    if (type < 0 || type >= 7) return false;
    if (r < 0 || r >= MAX_TILES || c < 0 || c >= MAX_TILES) return false;
    if (sh->BOARD[r][c] != ' ') return false;
    if (handCount(sh, sh->Current_Player, type) <= 0) return false;

    char piece = handPiece(sh->Current_Player, type);
    if (mustPromote(piece, r)) return false;

    if (type == 0) {
        for (int i = 0; i < MAX_TILES; i++) {
            if (sh->BOARD[i][c] == piece && !sh->promoted[i][c]) return false;
        }
    }

    Shogi temp = *sh;
    temp.BOARD[r][c] = piece;
    temp.promoted[r][c] = false;
    return !kingincheck(&temp, sh->Current_Player);
}

bool hasLegalMove(const Shogi* sh) {
    for (int r = 0; r < MAX_TILES; r++) {
        for (int c = 0; c < MAX_TILES; c++) {
            for (int type = 0; type < 7; type++) {
                if (validDrop(sh, type, r, c)) return true;
            }
            for (int r2 = 0; r2 < MAX_TILES; r2++) {
                for (int c2 = 0; c2 < MAX_TILES; c2++) {
                    if (validmove(sh, r, c, r2, c2)) return true;
                }
            }
        }
    }
    return false;
}

void checkGameOver(Shogi* sh) {
    bool check = kingincheck(sh, sh->Current_Player);
    if (!hasLegalMove(sh)) {
        sh->gameover = true;
        cout << (check ? "Checkmate! " : "No legal moves. ")
             << (sh->Current_Player == 'S' ? "Gote" : "Sente") << " wins.\n";
    }
    else if (check) {
        cout << "Check!\n";
    }
}

void endTurn(Shogi* sh) {
    sh->Current_Player = (sh->Current_Player == 'S') ? 'G' : 'S';
    cout << "Next turn is " << sh->Current_Player << endl;
    checkGameOver(sh);
}

void clearSelection(Shogi* sh) {
    sh->selecthand = 0;
    sh->selectel = false;
    sh->selectrow = -1;
    sh->selectcol = -1;
}

void dropPiece(Shogi* sh, int type, int r, int c) {
    if (!validDrop(sh, type, r, c)) {
        cout << "Illegal drop.\n";
        clearSelection(sh);
        return;
    }
    sh->BOARD[r][c] = handPiece(sh->Current_Player, type);
    sh->promoted[r][c] = false;
    if (sh->Current_Player == 'S') sh->sentehand[type]--;
    else sh->gotehand[type]--;
    clearSelection(sh);
    endTurn(sh);
}

void handleClick(Shogi* sh, int row, int column) {
    if (sh->gameover) return;
    if (row < 0 || row >= MAX_TILES || column < 0 || column > MAX_TILES + 1) return;

    if (column == 0 || column == MAX_TILES + 1) {
        char side = (column == 0) ? 'G' : 'S';
        clearSelection(sh);
        if (side == sh->Current_Player && row < 7 && handCount(sh, side, row) > 0) {
            sh->selecthand = row + 1;
        }
        return;
    }

    int c = column - 1;
    if (sh->selecthand > 0 && !currentplayer(sh->Current_Player, sh->BOARD[row][c])) {
        dropPiece(sh, sh->selecthand - 1, row, c);
        return;
    }
    sh->selecthand = 0;
    Check_IF_Piece_Player(sh, row, c);
}

void draw_hands(sf::RenderWindow& window, const Shogi* sh, const sf::Font& font) {
    float size = float(TILES_SIZE);

    for (int side = 0; side < 2; side++) {
        char player = (side == 0) ? 'G' : 'S';
        float x = (side == 0) ? 0.f : (MAX_TILES + 1) * size;

        for (int type = 0; type < 7; type++) {
            int count = handCount(sh, player, type);
            if (count <= 0) continue;

            if (sh->selecthand == type + 1 && sh->Current_Player == player) {
                sf::RectangleShape mark({ size, size });
                mark.setFillColor(sf::Color(255, 255, 0, 110));
                mark.setPosition({ x, type * size });
                window.draw(mark);
            }

            sf::Sprite sprite(texture[Texture_Index(handPiece(player, type))]);
            sprite.setPosition({ x, type * size });
            sprite.setScale({ 0.25f, 0.25f });
            window.draw(sprite);

            sf::Text text(font, to_string(count), 20);
            text.setFillColor(sf::Color::White);
            text.setPosition({ x + size - 24.f, type * size + size - 28.f });
            window.draw(text);
        }
    }

    if (sh->selecthand == 0) return;

    sf::RectangleShape highlight({ size, size });
    highlight.setFillColor(sf::Color(0, 255, 0, 100));
    for (int r = 0; r < MAX_TILES; r++) {
        for (int c = 0; c < MAX_TILES; c++) {
            if (validDrop(sh, sh->selecthand - 1, r, c)) {
                highlight.setPosition({ (c + 1) * size, r * size });
                window.draw(highlight);
            }
        }
    }
}

void showCommands() {
    cout << "drop <p/l/n/s/g/b/r> <row 1-9> <column 1-9>\n"
         << "save\n"
         << "resign\n"
         << "help\n"
         << "Rows count from the top, columns from the left.\n";
}

void runCommand(Shogi* sh) {
    string line, word, extra;
    cout << "Command: ";
    if (!getline(cin, line)) return;

    stringstream ss(line);
    ss >> word;

    if (word == "drop" && !sh->gameover) {
        char piece;
        int row, column;
        if (!(ss >> piece >> row >> column) || ss >> extra ||
            HAND_PIECES.find(char(tolower(piece))) == string::npos ||
            row < 1 || row > MAX_TILES || column < 1 || column > MAX_TILES) {
            cout << "Usage: drop p 5 5\n";
            return;
        }
        dropPiece(sh, int(HAND_PIECES.find(char(tolower(piece)))), row - 1, column - 1);
    }
    else if (word == "save" && !(ss >> extra)) {
        cout << (saveGame(sh, "save.txt") ? "Game saved.\n" : "Save failed.\n");
    }
    else if (word == "resign" && !(ss >> extra) && !sh->gameover) {
        sh->gameover = true;
        clearSelection(sh);
        cout << (sh->Current_Player == 'S' ? "Gote" : "Sente") << " wins by resignation.\n";
    }
    else if (word == "help" && !(ss >> extra)) {
        showCommands();
    }
    else {
        cout << "Invalid command. Type help.\n";
    }
}