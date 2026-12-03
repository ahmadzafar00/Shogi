#include "Shogi.h"
#include "Texture.cpp"




//Sente , GOTE

#include "Piece_Movement.cpp"

void load_Windows(Shogi* sh) {
    load_Textures();
    Initial_Board(sh);

    const int WINDOW_SIZE_Length = (int)((MAX_TILES)*TILES_SIZE);
    const int WINDOW_SIZE_WIDTH = (int)((MAX_TILES + 2) * TILES_SIZE);


    sf::Time t1 = sf::microseconds(10000);
    sf::RenderWindow window(sf::VideoMode({ WINDOW_SIZE_WIDTH ,WINDOW_SIZE_Length }), "SUZIka Chan", sf::Style::Close);
    sf::RectangleShape square({ TILES_SIZE , TILES_SIZE });
    square.setOutlineThickness(-1.f);

    sf::Font font("C:\\Windows\\Fonts\\arial.ttf");

    while (window.isOpen()) {

        while (const optional event = window.pollEvent()) {

            if (auto* key = event->getIf<sf::Event::KeyPressed>()) {

                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }

            if (auto* key = event->getIf<sf::Event::MouseButtonPressed>()) {

                if (key->button == sf::Mouse::Button::Left) {

                    int x1 = (key->position.x / TILES_SIZE) - 1;
                    int y1 = key->position.y / TILES_SIZE;
                    Check_IF_Piece_Player(sh, y1, x1);
                }
            }


        }

        window.clear();


        for (int i = 0; i < MAX_TILES + 2; i++) {

            for (int j = 0; j < MAX_TILES; j++) {


                square.setFillColor(sf::Color(181, 101, 29));

                square.setOutlineColor(sf::Color::Black);
                square.setPosition({ float(i * TILES_SIZE) , float(j * TILES_SIZE) });

                if (i == 0 || i == MAX_TILES + 1) {
                    square.setFillColor(sf::Color::Black);
                }
                window.draw(square);


            }
        }
        sf::RectangleShape borderline({ 4.f,float(MAX_TILES * TILES_SIZE) });
        borderline.setFillColor(sf::Color(220, 180, 110));
        borderline.setPosition({ float(TILES_SIZE) - 2.f,0.f });
        window.draw(borderline);
        borderline.setPosition({ float((MAX_TILES + 1) * TILES_SIZE) - 2.f,0.f });
        window.draw(borderline);


        for (int x_axis = 0; x_axis < MAX_TILES; x_axis++) {

            for (int y_axis = 0; y_axis < MAX_TILES; y_axis++) {


                int index = Texture_Index(sh->BOARD[x_axis][y_axis]);


                if (index == -1) continue;
                if (index == -2) {
                    cout << "Something Went Wrong. :( " << endl;
                    return;
                }
                int x_Position = y_axis + 1;
                int y_Position = x_axis;
                sf::Sprite sprite(texture[index]);
                sprite.setPosition({ float(x_Position * TILES_SIZE) , float(y_Position * TILES_SIZE) });
                texture[index].setSmooth(true);
                sprite.setScale({ 0.25,0.25 });
                window.draw(sprite);

            }
        }

        const char senteorder[7] = { 'p','l','n','s','g','b','r' };
        const char goteorder[7] = { 'P','L','N','S','G','B','R' };
        for (int id = 0;id < 7;id++) {
            if (sh->gotehand[id] > 0) {
                int texid = Texture_Index(goteorder[id]);
                if (texid >= 0) {
                    sf::Sprite handSprite(texture[texid]);
                    handSprite.setPosition({ 0.f,float(id * TILES_SIZE) });
                    handSprite.setScale({ 0.25f,0.25f });
                    window.draw(handSprite);

                    sf::Text countText(font, 'x' + to_string(sh->gotehand[id]), 16);
                    countText.setFillColor(sf::Color::White);
                    countText.setPosition({ 42.f,float(id * TILES_SIZE + 45) });
                    window.draw(countText);

                    if (sh->sentehand[id] > 0) {
                        int texid = Texture_Index(senteorder[id]);
                        if (texid >= 0) {
                            float rightX = float((MAX_TILES + 1) * TILES_SIZE);
                            float rightY = float((id + 2) * TILES_SIZE);

                            sf::Sprite handSprite(texture[texid]);
                            handSprite.setPosition({ rightX,rightY });
                            handSprite.setScale({ 0.25f,0.25f });
                            window.draw(handSprite);

                            sf::Text countText(font, "x" + to_string(sh->sentehand[id]), 16);
                            countText.setFillColor(sf::Color::White);
                            countText.setPosition({ rightX + 42.f,rightY + 45.f });
                            window.draw(countText);
                        }
                    }
                }
            }
        }

        window.display();
    }
}

void Initial_Board(Shogi* S) {

    const char BOARD[MAX_TILES][MAX_TILES] =
    {
        { 'L' , 'N' , 'S' , 'G' , 'K' , 'G' , 'S' , 'N' , 'L' },
        { ' ' , 'R' , ' ' , ' ' , ' ' , ' ' , ' ' , 'B' , ' ' },
        { 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' , 'P' },
        { ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        { ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        { ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' , ' ' },
        { 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' , 'p' },
        { ' ' , 'b' , ' ' , ' ' , ' ' , ' ' , ' ' , 'r' , ' ' },
        { 'l' , 'n' , 's' , 'g' , 'k' , 'g' , 's' , 'n' , 'l' },
    };

    for (int i = 0; i < MAX_TILES; i++) {
        for (int j = 0; j < MAX_TILES; j++) {
            S->BOARD[i][j] = BOARD[i][j];
        }
    }

}

void Check_IF_Piece_Player(Shogi* s, int r, int c) {
    if (r < 0 || r >= MAX_TILES || c < 0 || c >= MAX_TILES) return;
    cout << r << " " << c << s->BOARD[r][c] << endl;
    if (s->BOARD[r][c] == ' ') {
        boardclick(s, r, c);
        return;
    }
    if (s->Current_Player == 'S') {
        if (s->BOARD[r][c] > 'a' - 1 && s->BOARD[r][c] < 'z' + 1) {
            cout << "Correct Player Chose Correct Piece." << endl;
        }
    }
    boardclick(s, r, c);
}