#pragma once
#include "Shogi.h"
bool inZone(char player, int row) {
    return player == 'S' ? row <= 2 : row >= MAX_TILES - 3;
}

bool canPromote(char piece) {
    const string pieces = "plnsbrPLNSBR";
    return pieces.find(piece) != string::npos;
}

bool mustPromote(char piece, int row) {
    if (piece == 'p' || piece == 'l') return row == 0;
    if (piece == 'P' || piece == 'L') return row == MAX_TILES - 1;
    if (piece == 'n') return row <= 1;
    if (piece == 'N') return row >= MAX_TILES - 2;
    return false;
}

bool decidePromotion(const Shogi* sh, int r1, int c1, int r2, int c2) {
    char piece = sh->BOARD[r1][c1];
    if (sh->promoted[r1][c1]) return true;
    if (!canPromote(piece)) return false;
    if (!inZone(sh->Current_Player, r1) && !inZone(sh->Current_Player, r2)) return false;
    if (mustPromote(piece, r2)) return true;

    string answer;
    while (true) {
        cout << "Promote? (y/n): ";
        if (!getline(cin, answer)) return false;
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        cout << "Enter y or n.\n";
    }
}

bool promotedReach(const Shogi* sh, char piece, int r1, int c1, int r2, int c2) {
    if (piece == 'r' || piece == 'R') {
        if (validkingmove(piece, r1, c1, r2, c2)) return true;
        return validrookmove(piece, r1, c1, r2, c2) && pathclear(sh, r1, c1, r2, c2);
    }
    if (piece == 'b' || piece == 'B') {
        if (validkingmove(piece, r1, c1, r2, c2)) return true;
        return validbishopmove(piece, r1, c1, r2, c2) && pathclear(sh, r1, c1, r2, c2);
    }
    return validgoldmove(senete(piece) ? 'g' : 'G', r1, c1, r2, c2);
}

int Promoted_Index(char ch) {
    int offset = gote(ch) ? 15 : 0;
    switch (ch) {
    case 's': case 'S': return 8 + offset;
    case 'n': case 'N': return 9 + offset;
    case 'l': case 'L': return 10 + offset;
    case 'r': case 'R': return 12 + offset;
    case 'p': case 'P': return 13 + offset;
    case 'b': case 'B': return 14 + offset;
    }
    return -2;
}