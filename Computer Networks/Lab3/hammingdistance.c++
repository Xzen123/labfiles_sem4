#include <iostream>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;
int hammingDistance(string a, string b) {
    int count = 0;
    for(int i = 0; i < a.length(); i++) {
        if(a[i] != b[i]) count++;
    }
    return count;
}
int main() {
    cout << "HAMMING DISTANCE CALCULATOR\n";
    string pairs[][2] = {
        {"00000", "01011"},
        {"00000", "10101"},
        {"01011", "10101"},
        {"01011", "11110"},
        {"00000", "11110"},
        {"10101", "11110"}
    };    
    int minDist = INT_MAX;
    cout << "Calculating Hamming distances between codewords:\n";
    for(int i = 0; i < 6; i++) {
        int dist = hammingDistance(pairs[i][0], pairs[i][1]);
        cout << "d(" << pairs[i][0] << ", " << pairs[i][1] << ") = " << dist << endl;
        minDist = min(minDist, dist);
    }
    cout << "Minimum Hamming Distance (d_min) = " << minDist << endl;
    return 0;
}