#pragma once
#ifndef SHOGI_H
#define SHOGI_H

const int MAX_TILES = 9;
const int TILES_SIZE = 70.f;

struct Shogi;
#include<iostream>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <string>
void load_Textures();
void load_Windows(Shogi *sh);
void Initial_Board(Shogi *S);
int Texture_Index(char ch);
void Check_IF_Piece_Player(Shogi *s , int r , int c);

struct Shogi {
    char BOARD[MAX_TILES][MAX_TILES + 2];

    char Current_Player = 'S';
    int score1 = 0;
    int score2 = 0;
    bool over = false;
    bool selectel = false;
    int selectrow = -1;
    int selectcol = -1;

    int sentehand[7] = { 0 };
    int gotehand[7] = { 0 };
};

bool validmove(const Shogi* sh, int r1, int c1, int r2, int c2);
void boardclick(Shogi* sh, int r, int c);
using namespace std;








#endif