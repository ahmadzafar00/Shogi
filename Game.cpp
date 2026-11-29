
#include"Shogi.cpp"

//Joined
int main(){
    Shogi shogi = {};
    int choice;
    cout << "Enter Choice: ";
    cin >> choice;

    switch(choice){
        case 1:
        {
            load_Windows(&shogi);
        }
    }
    

    return 0;
}