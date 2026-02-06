#include<iostream>
#include<cstring>
using namespace std;

void bitstuffing(char arr[]){
    int count=0;
    int len = strlen(arr);
    cout << "Bit Stuffed Data: ";
    for(int i=0;i<len;i++) {
        cout << arr[i];
        if(arr[i]=='1'){
            count++;
            if(count==5){
                if(i+1 < len && arr[i+1]=='0')  
                    cout << "";  
                else
                    cout << '0';
                count = 0;
            }
        }
        else{
            count=0;
        }
    }
    cout << endl;
}

int main() {
    char arr[100];
    cout << "Enter the string: ";
    cin >> arr;
    bitstuffing(arr);
    return 0;
}