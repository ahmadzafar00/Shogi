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
    bool selectel = false;
    int selectrow = -1;
    int selectcol = -1;

    int sentehand[7] = { 0 };
    int gotehand[7] = { 0 };

    bool promoted[MAX_TILES][MAX_TILES];

    int selecthand;
    bool gameover;
};

bool validmove(const Shogi* sh, int r1, int c1, int r2, int c2);
void boardclick(Shogi* sh, int r, int c);
bool saveGame(const Shogi* sh, const std::string& file);
bool loadGame(Shogi* sh, const std::string& file);
int gethandIndex(char piece);
bool validkingmove(char piece, int r1, int c1, int r2, int c2);
bool validrookmove(char piece, int r1, int c1, int r2, int c2);
bool validbishopmove(char piece, int r1, int c1, int r2, int c2);
bool pathclear(const Shogi* sh, int r1, int c1, int r2, int c2);
bool promotedReach(const Shogi* sh, char piece, int r1, int c1, int r2, int c2);
bool decidePromotion(const Shogi* sh, int r1, int c1, int r2, int c2);
bool validgoldmove(char piece, int r1, int c1, int r2, int c2);
void draw_hands(sf::RenderWindow& window, const Shogi* sh, const sf::Font& font);
bool currentplayer(char player,char piece);
bool kingincheck(const Shogi* sh, char player);
void Initial_Board(Shogi* S);
void load_Windows(Shogi* sh);
void endTurn(Shogi* sh);
void Check_IF_Piece_Player(Shogi* s, int r, int c);
bool senete(char ch);
bool gote(char ch);
void Initial_Board(Shogi* S);
void showMenu();
void load_Windows(Shogi* sh);
void newGame();
void loadSavedGame();
void showHelp();
int Promoted_Index(char ch);
bool canPromote(char piece);
bool mustPromote(char piece, int row);
using namespace std;








#endif