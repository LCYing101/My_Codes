int main(){
    int a= 1;
    int x = 1e4;
    for( int i = 1;i< x;i++)
        for(int j = 1;j< 1e4;j++)
            a = i+j % 10;

    return 0;
}
