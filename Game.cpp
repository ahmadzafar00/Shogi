
#include"Shogi.cpp"


int main() {
    string choice;

    while (true) {
        showMenu();
        if (!getline(cin, choice)) break;

        if (choice == "1") newGame();
        else if (choice == "2") loadSavedGame();
        else if (choice == "3") showHelp();
        else if (choice == "4") break;
        else cout << "Invalid choice. Enter 1 to 4.\n";
    }
    return 0;
}