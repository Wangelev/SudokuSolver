#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

int a[9][9];

bool row(int i, int j, int n){
    for (int g=0; g<9; g++){
        if(a[i][g]==n){
            return 0;
        }
    }
    return 1;
}

bool column(int i, int j, int n){
    for (int g=0; g<9; g++){
        if(a[g][j]==n){
            return 0;
        }
    }
    return 1;
}

bool square(int i, int j, int n){
    int r = ceill((i + 1)/3.);
    int c = ceill((j + 1)/3.);
    for (int g = (r -1)*3; g<(r -1)*3+3; g++){
        for (int h = (c-1)*3; h<(c-1)*3+3; h++){
            if(a[g][h] == n){
                return 0;
            }
        }
    }
    return 1;
}


int main(int argc, char* argv[]) {

    int un = 0, r, c, tmp;
    bool b = 1;

    if (argc < 2) {
        cout << "Usage: ./sudoku_solver <input_file>\n";
        return 1;
    }

    const char* filename = argv[1];
    ifstream in(filename);

    if(!in.is_open()){
        cout << "Problems with file\n";
        return 0;
    }
    
    for (int i = 0; i<9; i++){
        for (int j = 0; j<9; j++){
            in >> a[i][j];
            if (!a[i][j]){
                un++;
            }
        }
    }
    in.close();

    // mainloop()
    while(un && b){
        b=0;
        for (int i=0; i<9; i++){
            for (int j=0; j<9; j++){
                if(a[i][j]){
                    continue;
                }
                tmp = 0;
                for (int x=1; x<10; x++){
                    if(row(i,j,x) && column(i,j,x) && square(i,j,x)){
                        if (!tmp){
                            tmp = x;
                        }
                        else{
                            tmp = 0;
                            break;
                        }
                    }
                }
                if (tmp){
                    a[i][j] = tmp;
                    b =1;
                    un --;
                }
            }
        }
        if(!b){
            cout << "I cannot solve the sudoku !" << endl;
        }
        
        cout << "\n\n\n\n\n";
        for (int i = 0; i<9; i++){
            for (int j=0; j<9; j++){
                cout << a[i][j] << " ";
            }
            cout << endl;
        }
        if (!un){
            cout << "\n";
            cout << "I solved the sudoku !" << endl;
            break;
        }
    }
    return 0;
}