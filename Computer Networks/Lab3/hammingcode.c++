#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
using namespace std;

// ==================== HAMMING CODE FUNCTIONS ====================
int countRedundantBits(int m) {
    int r = 0;
    while((1 << r) < m + r + 1) {
        r++;
    }
    return r;
}

bool isPowerOfTwo(int n) {
    return (n & (n - 1)) == 0;
}

string encodeHamming(string data) {
    int m = data.length();
    int r = countRedundantBits(m);
    int n = m + r;
    
    vector<int> encoded(n + 1, 0);
    
    // Place data bits (skip positions that are powers of 2)
    int j = 0;
    for(int i = 1; i <= n; i++) {
        if(!isPowerOfTwo(i)) {
            encoded[i] = data[j++] - '0';
        }
    }
    
    // Calculate parity bits
    for(int i = 0; i < r; i++) {
        int parityPos = (1 << i);
        int parity = 0;
        
        for(int k = parityPos; k <= n; k++) {
            if(k & parityPos) {
                parity ^= encoded[k];
            }
        }
        encoded[parityPos] = parity;
    }
    
    string result = "";
    for(int i = 1; i <= n; i++) {
        result += to_string(encoded[i]);
    }
    return result;
}

void hammingCode8Bit() {
    cout << "\n8-BIT HAMMING CODE ENCODING\n";
    
    string data = "10101111";
    int m = data.length();
    int r = countRedundantBits(m);
    
    cout << "Original Data: " << data << endl;
    cout << "Number of data bits (m): " << m << endl;
    cout << "Number of redundant bits (r): " << r << endl;
    cout << "Total bits after encoding: " << m + r << endl;
    
    string encoded = encodeHamming(data);
    cout << "\nEncoded Binary Value: " << encoded << endl;
    
    cout << "\nBit positions breakdown:\n";
    cout << "Position:  ";
    for(int i = 1; i <= encoded.length(); i++) {
        cout << i << "  ";
    }
    cout << "\nBit Value: ";
    for(int i = 0; i < encoded.length(); i++) {
        cout << encoded[i] << "  ";
    }
    cout << endl;
}

void hammingCode16Bit() {
    cout << "\n16-BIT HAMMING CODE\n";
    
    string data = "1101001100110101";
    int m = data.length();
    int r = countRedundantBits(m);
    
    cout << "Original 16-bit Message: " << data << endl;
    cout << "Number of data bits (m): " << m << endl;
    cout << "Number of check bits needed (r): " << r << endl;
    cout << "Verification: 2^" << r << " = " << (1 << r);
    cout << " >= " << m + r + 1 << " (m + r + 1)\n";
    cout << "Total bits after encoding: " << m + r << endl;
    
    string encoded = encodeHamming(data);
    cout << "\nEncoded Bit Pattern: " << encoded << endl;
    
    cout << "\nDetailed Position Breakdown:\n";
    cout << "Position:  ";
    for(int i = 1; i <= encoded.length(); i++) {
        printf("%2d ", i);
    }
    cout << "\nBit Value: ";
    for(int i = 0; i < encoded.length(); i++) {
        printf(" %c ", encoded[i]);
    }
    cout << "\n\nParity bit positions: 1, 2, 4, 8, 16\n";
    
    // Show which positions each parity bit covers
    cout << "\nParity bit coverage:\n";
    for(int i = 0; i < r; i++) {
        int pos = (1 << i);
        cout << "P" << pos << " covers positions: ";
        for(int j = pos; j <= encoded.length(); j++) {
            if(j & pos) cout << j << " ";
        }
        cout << endl;
    }
}

int main() {
    cout << "HAMMING CODE - ERROR DETECTION & CORRECTION\n";
    
    hammingCode8Bit();
    hammingCode16Bit();
    
    return 0;
}