#include <iostream>
#include <string>
using namespace std;

int main(){

    string chars = "@#S%?*+;:,.";
    
    int image[5][10] =
    {
        {  0,  0,  0, 25, 25, 50, 50, 75, 75,100 },
        {  0,  0, 25, 50, 50, 75, 75,100,100,125 },
        { 25, 25, 50, 75, 75,100,100,125,125,150 },
        { 50, 50, 75,100,100,125,125,150,150,175 },
        { 75, 75,100,125,125,150,150,175,175,200 }
    };
    
    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 10; j++){
            int brightness = image[i][j];
            int index = brightness * chars.length() / 255;
            cout << chars[index];
        }
        cout << endl;
    }

    return 0;
}