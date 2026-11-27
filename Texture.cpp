#include"Shogi.h"

void load_Textures(){

    texture[0].loadFromFile("Pieces/0FU.png");
    texture[1].loadFromFile("Pieces/0GI.png");
    texture[2].loadFromFile("Pieces/0GY.png");
    texture[3].loadFromFile("Pieces/0HI.png");
    texture[4].loadFromFile("Pieces/0KA.png");
    texture[5].loadFromFile("Pieces/0KE.png");
    texture[6].loadFromFile("Pieces/0KI.png");
    texture[7].loadFromFile("Pieces/0KY.png");
    texture[8].loadFromFile("Pieces/0NG.png");
    texture[9].loadFromFile("Pieces/0NK.png");
    texture[10].loadFromFile("Pieces/0NY.png");
    texture[11].loadFromFile("Pieces/0OU.png");
    texture[12].loadFromFile("Pieces/0RY.png");
    texture[13].loadFromFile("Pieces/0TO.png");
    texture[14].loadFromFile("Pieces/0UM.png");
    texture[15].loadFromFile("Pieces/1FU.png");
    texture[16].loadFromFile("Pieces/1GI.png");
    texture[17].loadFromFile("Pieces/1GY.png");
    texture[18].loadFromFile("Pieces/1HI.png");
    texture[19].loadFromFile("Pieces/1KA.png");
    texture[20].loadFromFile("Pieces/1KE.png");
    texture[21].loadFromFile("Pieces/1KI.png");
    texture[22].loadFromFile("Pieces/1KY.png");
    texture[23].loadFromFile("Pieces/1NG.png");
    texture[24].loadFromFile("Pieces/1NK.png");
    texture[25].loadFromFile("Pieces/1NY.png");
    texture[26].loadFromFile("Pieces/1OU.png");
    texture[27].loadFromFile("Pieces/1RY.png");
    texture[28].loadFromFile("Pieces/1TO.png");
    texture[29].loadFromFile("Pieces/1UM.png");
 
    
    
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