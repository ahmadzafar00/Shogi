#pragma once
#include <fstream>
#include <string>
#include "Shogi.h"
using namespace std;

const int MAX_SAVES = 100;

bool saveGame(const Shogi* sh, const string& file) {
    ofstream out(file);
    if (!out) return false;

    out << sh->Current_Player << '\n';
    for (int r = 0; r < MAX_TILES; r++) {
        for (int c = 0; c < MAX_TILES; c++) {
            char ch = sh->BOARD[r][c];
            out << (ch == ' ' ? '.' : ch);
        }
        out << '\n';
    }
    for (int i = 0; i < 7; i++) out << sh->sentehand[i] << ' ';
    out << '\n';
    for (int i = 0; i < 7; i++) out << sh->gotehand[i] << ' ';
    out << '\n';
    for (int r = 0; r < MAX_TILES; r++) {
        for (int c = 0; c < MAX_TILES; c++) out << sh->promoted[r][c];
        out << '\n';
    }

    out.flush();
    return out.good();
}

bool loadGame(Shogi* sh, const string& file) {
    ifstream in(file);
    if (!in) return false;

    Shogi temp = {};
    string line;

    if (!getline(in, line) || (line != "S" && line != "G")) return false;
    temp.Current_Player = line[0];

    const int limit[7] = { 18, 4, 4, 4, 4, 2, 2 };
    int total[7] = {};
    int senteKings = 0, goteKings = 0;
    const string valid = ".plnsgbrkPLNSGBRK";

    for (int r = 0; r < MAX_TILES; r++) {
        if (!getline(in, line) || line.size() != MAX_TILES) return false;
        for (int c = 0; c < MAX_TILES; c++) {
            char ch = line[c];
            if (valid.find(ch) == string::npos) return false;
            temp.BOARD[r][c] = (ch == '.') ? ' ' : ch;
            if (ch == 'k') senteKings++;
            if (ch == 'K') goteKings++;
            int id = gethandIndex(ch);
            if (id != -1) total[id]++;
        }
    }
    if (senteKings != 1 || goteKings != 1) return false;

    for (int i = 0; i < 7; i++) {
        if (!(in >> temp.sentehand[i]) || temp.sentehand[i] < 0 || temp.sentehand[i] > limit[i]) return false;
    }
    for (int i = 0; i < 7; i++) {
        if (!(in >> temp.gotehand[i]) || temp.gotehand[i] < 0 || temp.gotehand[i] > limit[i]) return false;
        if (total[i] + temp.sentehand[i] + temp.gotehand[i] > limit[i]) return false;
    }
    for (int r = 0; r < MAX_TILES; r++) {
        if (!(in >> line) || line.size() != MAX_TILES) return false;
        for (int c = 0; c < MAX_TILES; c++) {
            if (line[c] != '0' && line[c] != '1') return false;
            if (line[c] == '1' && !canPromote(temp.BOARD[r][c])) return false;
            temp.promoted[r][c] = line[c] == '1';
        }
    }
    if (in >> line) return false;

    *sh = temp;
    return true;
}

string saveName(int id) {
    return "save_" + to_string(id) + ".txt";
}

bool saveExists(int id) {
    ifstream in(saveName(id));
    return in.good();
}

void saveNewGame(const Shogi* sh) {
    for (int id = 1; id <= MAX_SAVES; id++) {
        if (saveExists(id)) continue;
        if (saveGame(sh, saveName(id))) cout << "Game saved with ID " << id << endl;
        else cout << "Save failed.\n";
        return;
    }
    cout << "Save limit reached. Delete an old save.\n";
}

void showMenu() {
    cout << "\n=== SHOGI ===\n"
         << "1. New game\n"
         << "2. Load game\n"
         << "3. Help\n"
         << "4. Quit\n"
         << "Enter choice: ";
}

void showHelp() {
    cout << "\nClick your piece, then a highlighted square.\n"
         << "S   : save game\n"
         << "C   : type a command (drop, save, resign, help)\n"
         << "Esc : close the board and return to the menu\n";
}

void newGame() {
    Shogi shogi = {};
    shogi.Current_Player = 'S';
    Initial_Board(&shogi);
    load_Windows(&shogi);
}

void loadSavedGame() {
    bool found = false;
    cout << "Saved IDs: ";
    for (int id = 1; id <= MAX_SAVES; id++) {
        if (saveExists(id)) {
            cout << id << " ";
            found = true;
        }
    }
    if (!found) {
        cout << "none\n";
        return;
    }

    string input;
    cout << "\nEnter ID: ";
    if (!getline(cin, input)) return;

    if (input.empty() || input.size() > 3 || input.find_first_not_of("0123456789") != string::npos) {
        cout << "Invalid ID.\n";
        return;
    }

    Shogi shogi = {};
    if (loadGame(&shogi, saveName(stoi(input)))) load_Windows(&shogi);
    else cout << "Save not found, or the file is invalid.\n";
}