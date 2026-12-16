#pragma once
#include "Shogi.h"
sf::Texture texture[30];


void load_Textures(){

    const string name[] = {"FU" , "GI" , "GY" , "HI" , "KA" , "KE" , "KI" , "KY" , "NG" , "NK" , "NY" , "OU" , "RY" , "TO" , "UM"};

    for(int i = 0 ; i < 15 ; i++){

        string S = "Pieces/0" + name[i] + ".png";
        string G = "Pieces/1" + name[i] + ".png";

        if(!texture[i].loadFromFile(S)) cout << "Failed To Load Picture " << S << endl;  
        if(!texture[i+15].loadFromFile(G)) cout << "Failed To Load Picture " << S << endl;  
    }


    
    return;
}

int Texture_Index(char ch){

    switch(ch){
        case 'p':
            return 0;
        case 's':
            return 1;
        case 'k':
            return 2;
        case 'r':
            return 3;
        case 'b':
            return 4;
        case 'n':
            return 5;
        case 'g':
            return 6;
        case 'l':
            return 7;
        
        case 'P':
            return 15;
        case 'S':
            return 16;
        case 'K':
            return 17;
        case 'R':
            return 18;
        case 'B':
            return 19;
        case 'N':
            return 20;
        case 'G':
            return 21;
        case 'L':
            return 22;
        case ' ':
            return -1;

    }
    return -2;
}