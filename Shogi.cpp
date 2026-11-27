
#include "Shogi.h"
#include "Texture.cpp"


    const int MAX_TILES = 9;
    const int TILES_SIZE = 70.f;

    //Sente , GOTE
struct Shogi{
    char BOARD[MAX_TILES][MAX_TILES + 2];
   
    char Current_Player = 'S';
    int score1;
    int score2;
    bool over;
};


void load_Windows(Shogi *sh){
    load_Textures();
    Initial_Board(sh);

    const int WINDOW_SIZE_Length = (int)((MAX_TILES) * TILES_SIZE);
    const int WINDOW_SIZE_WIDTH = (int)((MAX_TILES + 2) * TILES_SIZE);


    sf::Time t1 = sf::microseconds(10000);
    sf::RenderWindow window(sf::VideoMode({WINDOW_SIZE_WIDTH ,WINDOW_SIZE_Length}) , "SUZIka Chan" , sf::Style::Close);
    sf::RectangleShape square({TILES_SIZE , TILES_SIZE});
    square.setOutlineThickness(-1.f);

    while(window.isOpen()){

        while(const optional event = window.pollEvent()){

            if( auto *key = event->getIf<sf::Event::KeyPressed>()){

                if(key->code == sf::Keyboard::Key::Escape){
                    window.close();
                }
            }

            if(auto *key = event->getIf<sf::Event::MouseButtonPressed>()){

                if(key->button == sf::Mouse::Button::Left){

                    int x1 = (key->position.x / TILES_SIZE);
                    int y1 = key->position.y / TILES_SIZE;
                    Check_IF_Piece_Player(sh ,x1 , y1);
                }
            }
            
           
        }

        window.clear();
  

        for(int i = 0 ; i < MAX_TILES + 2 ; i++){

            for(int j = 0 ; j < MAX_TILES; j++){


                square.setFillColor(sf::Color(181, 101, 29));
            
                square.setOutlineColor(sf::Color::Black);
                square.setPosition({float(i *TILES_SIZE) , float(j * TILES_SIZE) });

                  if(i == 0 || i == MAX_TILES + 1){
                    square.setFillColor(sf::Color::Black);
                }
                window.draw(square);

               
            }
        }
        
          
            for(int x_axis = 0 ; x_axis < MAX_TILES ; x_axis++){

                for(int y_axis = 0 ; y_axis < MAX_TILES + 2 ; y_axis++){

            
                    int index = Texture_Index(sh->BOARD[x_axis][y_axis]);


                    if(index == -1) continue;
                    if(index == -2){
                        cout << "Something Went Wrong. :( " << endl;
                        return;
                    }   
                        int x_Position = y_axis ;
                        int y_Position = x_axis;
                        sf::Sprite sprite(texture[index]);
                        sprite.setPosition({float(x_Position *TILES_SIZE) , float(y_Position * TILES_SIZE) });
                        texture[index].setSmooth(true);
                        sprite.setScale({0.25,0.25});
                        window.draw(sprite);
                
                }   
        }
        
        window.display();
    }
}

void Initial_Board(Shogi *S){

    const char BOARD[MAX_TILES][MAX_TILES + 2] = 
    {  
        {  ' ' , 'L' , 'N' , 'S' , 'G' , 'K' , 'G' , 'S' , 'N' , 'L' , ' ' },
        {  ' ' , ' ' , 'R' , ' ' , ' ' , ' ' , ' ' , ' ' , 'B' , ' ' , ' ' },
        {  ' ' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , ' ' },
        {  ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        {  ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        {  ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        {  ' ' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , ' ' },
        {  ' ' , ' ' , 'b' , ' ' , ' ' , ' ' , ' ' , ' ' , 'r' , ' ' , ' ' },
        {  ' ' , 'l' , 'n' , 's' , 'g' , 'k' , 'g' , 's' , 'n' , 'l' , ' ' },
    };

    for(int i = 0 ; i < MAX_TILES ; i++){
        for(int j = 0 ; j < MAX_TILES + 2; j++){
            S->BOARD[i][j] = BOARD[i][j];
        }
    } 

}

void Check_IF_Piece_Player(Shogi *s , int r , int c){

    cout << r << " " << c << s->BOARD[c][r] << endl;
    if(s->BOARD[c][r] == ' ') return;

    if(s->Current_Player == 'S'){
        if( s->BOARD[c][r] > 'a'- 1 && s->BOARD[c][r] < 'z'+ 1){
            cout << "Correct Player Chose Correct Piece." << endl;
        }
    }

}