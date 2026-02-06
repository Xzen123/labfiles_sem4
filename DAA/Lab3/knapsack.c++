#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Item {
    int weight;
    int value;
    int id;
};


double knapsackByValue(vector<Item> items, int capacity) {
    sort(items.begin(), items.end(), [](Item a, Item b) {
        return a.value > b.value;
    });
    
    double totalValue = 0;
    int remainingCapacity = capacity;
    
    for (auto& item : items) {
        if (remainingCapacity == 0) break;
        
        if (item.weight <= remainingCapacity) {
            totalValue += item.value;
            remainingCapacity -= item.weight;
        } else {
            totalValue += item.value * ((double)remainingCapacity / item.weight);
            remainingCapacity = 0;
        }
    }
    
    return totalValue;
}

double knapsackByWeight(vector<Item> items, int capacity) {
    sort(items.begin(), items.end(), [](Item a, Item b) {
        return a.weight < b.weight;
    });
    
    double totalValue = 0;
    int remainingCapacity = capacity;
    
    for (auto& item : items) {
        if (remainingCapacity == 0) break;
        
        if (item.weight <= remainingCapacity) {
            totalValue += item.value;
            remainingCapacity -= item.weight;
        } else {
            totalValue += item.value * ((double)remainingCapacity / item.weight);
            remainingCapacity = 0;
        }
    }
    
    return totalValue;
}
double knapsackByRatio(vector<Item> items, int capacity) {
    sort(items.begin(), items.end(), [](Item a, Item b) {
        return (double)a.value/a.weight > (double)b.value/b.weight;
    });
    
    double totalValue = 0;
    int remainingCapacity = capacity;
    
    for (auto& item : items) {
        if (remainingCapacity == 0) break;
        
        if (item.weight <= remainingCapacity) {
            totalValue += item.value;
            remainingCapacity -= item.weight;
        } else {
            totalValue += item.value * ((double)remainingCapacity / item.weight);
            remainingCapacity = 0;
        }
    }
    
    return totalValue;
}

int main() {
    vector<Item> items = {
        {10, 60, 1},  // weight, value, id
        {20, 100, 2},
        {30, 120, 3}
    };
    int capacity = 50;
    
    cout << fixed << setprecision(2);
    cout << "Results for capacity = " << capacity << ":\n";
    cout << "Strategy (a) Max Value First: " << knapsackByValue(items, capacity) << endl;
    cout << "Strategy (b) Min Weight First: " << knapsackByWeight(items, capacity) << endl;
    cout << "Strategy (c) Ratio (OPTIMAL): " << knapsackByRatio(items, capacity) << endl;
    cout <<endl;
    cout <<endl;

    return 0;    
}