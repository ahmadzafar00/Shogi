#include "Shogi.h"
#include "Texture.cpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include "Piece_Movement.cpp"
#include "Promotion.cpp"
#include "Saveload.cpp"
#include "drop.cpp"



void draw_moves(sf::RenderWindow& window, Shogi* sh) {
    if (sh->selectel == false) return;
    sf::RectangleShape sel({TILES_SIZE , TILES_SIZE});
    sel.setFillColor(sf::Color(255 , 255, 0 , 110));
    
    sel.setPosition({(sh->selectcol + 1) * float(TILES_SIZE), sh->selectrow * float(TILES_SIZE)});
    sf::RectangleShape highlight({ TILES_SIZE , TILES_SIZE });
    highlight.setFillColor(sf::Color(0, 255, 0, 100));
    window.draw(sel);

    for (int r = 0; r < MAX_TILES; r++) {
        for (int c = 0; c < MAX_TILES; c++) {

            if (validmove(sh, sh->selectrow, sh->selectcol, r, c)) {
                highlight.setPosition({ float((c + 1) * TILES_SIZE) , float(r * TILES_SIZE) });
                window.draw(highlight);
            }

        }
    }
}
void load_Windows(Shogi* sh) {
    load_Textures();

    const int WINDOW_SIZE_Length = (int)((MAX_TILES)*TILES_SIZE);
    const int WINDOW_SIZE_WIDTH = (int)((MAX_TILES + 2) * TILES_SIZE);

    sf::Time t1 = sf::microseconds(10000);
    sf::RenderWindow window(sf::VideoMode({ WINDOW_SIZE_WIDTH ,WINDOW_SIZE_Length }), "SUZIka Chan", sf::Style::Close);
    sf::RectangleShape square({ TILES_SIZE , TILES_SIZE });
    square.setOutlineThickness(-1.f);

    sf::Font font("Font//arial.ttf");
    checkGameOver(sh);
    while (window.isOpen()) {

        while (const optional event = window.pollEvent()) {

            if (auto* key = event->getIf<sf::Event::KeyPressed>()) {

                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
                if (key->code == sf::Keyboard::Key::S) {
                    saveNewGame(sh);
                }
                if (key->code == sf::Keyboard::Key::C) {
                    runCommand(sh);
                }
            }

            if (auto* key = event->getIf<sf::Event::MouseButtonPressed>()) {

                if (key->button == sf::Mouse::Button::Left) {

                    int column = int(key->position.x / TILES_SIZE);
                    int row = int(key->position.y / TILES_SIZE);
                    handleClick(sh, row, column);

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

                int index = sh->promoted[x_axis][y_axis]
                    ? Promoted_Index(sh->BOARD[x_axis][y_axis])
                    : Texture_Index(sh->BOARD[x_axis][y_axis]);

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
        draw_moves(window, sh);
        draw_hands(window, sh, font);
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