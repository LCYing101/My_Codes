#include <iostream>
using namespace std;

char _map[100][100];
void generate_map(){

    for( char i = 'A'; i <='Z'; i++){
        for(char j = 'A';j <='Z';j++){
            if(  i + (j-'A') <= 'Z')
                _map[i][j] = i + (j-'A');
            else
                _map[i][j] = 'A' + (i + (j-'A') - 'Z')-1 ;
            // cout << _map[i][j];
        }
        // cout << "\n";
    }
}

string key;
string mi;


char toUp(char c){
    if( 'a' <=c && c <='z')
        return c-'a' +'A';
    return c;
}

char toLower(char c){
    if( 'A' <=c && c<='Z')
        return c-'A' +'a';
    return c;
}

int main(){
    generate_map();
    cin >> key >> mi;
    if( mi.length() > key.length() ){

        int idx = 0;
        for( int i = key.length() ;i < mi.length() ;i++) {
            key.push_back(key[idx++]);
        }
    }
    // cout << key << "\n";
    // cout << mi << "\n";
    for(int i = 0 ;i<key.length() ;i++ ){
        char a = key[i];
        char b = mi[i];

        char A = toUp(a);
        char B = toUp(b);

        char j;
        for(j = 'A' ;j <='Z' ;j++ ){
            if( _map[j][A] == B)
                break;
        }

        if( b <='z' && b >= 'a')
            cout << toLower(j);
        else
            cout << toUp(j);

    }
    return 0;
}