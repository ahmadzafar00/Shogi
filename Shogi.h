#ifndef SHOGI_H
#define SHOGI_H

struct Shogi;
#include<iostream>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
void load_Textures();
void load_Windows(Shogi *sh);
void Initial_Board(Shogi *S);
int Texture_Index(char ch);
void Check_IF_Piece_Player(Shogi *s , int r , int c);



sf::Texture texture[30];





#endif