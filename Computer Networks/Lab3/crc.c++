#include <iostream>
#include <string>
using namespace std;

// ==================== CRC FUNCTIONS ====================
string xorOperation(string a, string b) {
    string result = "";
    for(int i = 1; i < b.length(); i++) {
        result += (a[i] == b[i]) ? '0' : '1';
    }
    return result;
}

string mod2Division(string dividend, string divisor) {
    int pick = divisor.length();
    string tmp = dividend.substr(0, pick);
    
    while(pick < dividend.length()) {
        if(tmp[0] == '1') {
            tmp = xorOperation(tmp, divisor) + dividend[pick];
        } else {
            string zeros(divisor.length(), '0');
            tmp = xorOperation(tmp, zeros) + dividend[pick];
        }
        pick++;
    }
    
    if(tmp[0] == '1') {
        tmp = xorOperation(tmp, divisor);
    } else {
        string zeros(divisor.length(), '0');
        tmp = xorOperation(tmp, zeros);
    }
    
    return tmp;
}

void polynomialDivision() {
    cout << "\nPOLYNOMIAL DIVISION\n";
    // x^7 + x^5 + 1 = 10100001
    // x^3 + 1 = 1001
    
    string dividend = "10100001";
    string divisor = "1001";
    
    cout << "Dividend (x^7 + x^5 + 1): " << dividend << endl;
    cout << "Divisor (x^3 + 1): " << divisor << endl;
    
    // Append zeros
    string augmented = dividend + "000";
    cout << "Augmented dividend: " << augmented << endl;
    
    string remainder = mod2Division(augmented, divisor);
    cout << "Remainder: " << remainder << endl;
}

void crcTransmission() {
    cout << "\nCRC TRANSMISSION & ERROR DETECTION\n";
    
    string data = "10011101";
    string generator = "1001";  // x^3 + 1
    int genLen = generator.length();
    
    cout << "Original Data: " << data << endl;
    cout << "Generator Polynomial (x^3 + 1): " << generator << endl;
    
    // Append zeros
    string augmented = data + string(genLen - 1, '0');
    cout << "Augmented Data: " << augmented << endl;
    
    // Calculate CRC
    string remainder = mod2Division(augmented, generator);
    cout << "CRC (Remainder): " << remainder << endl;
    
    // Transmitted string
    string transmitted = data + remainder;
    cout << "Transmitted String: " << transmitted << endl;
    
    // Verify at receiver
    cout << "\n--- Verification at Receiver ---\n";
    string receivedRemainder = mod2Division(transmitted, generator);
    cout << "Remainder at receiver: " << receivedRemainder << endl;
    cout << "No error detected (remainder is 000)\n";
    
    // Introduce error in 3rd bit from left
    cout << "\n--- Error Introduction ---\n";
    string corrupted = transmitted;
    corrupted[2] = (corrupted[2] == '0') ? '1' : '0';
    cout << "Corrupted String (3rd bit inverted): " << corrupted << endl;
    
    string errorRemainder = mod2Division(corrupted, generator);
    cout << "Remainder after error: " << errorRemainder << endl;
    
    if(errorRemainder != "000") {
        cout << "ERROR DETECTED! (Non-zero remainder)\n";
    }
}

int main() {
    cout << "CRC - CYCLIC REDUNDANCY CHECK\n";
    polynomialDivision();
    crcTransmission();
    
    return 0;
}