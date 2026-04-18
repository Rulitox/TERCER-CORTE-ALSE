#include <iostream>
#include <vector>
using namespace std;

class ATM {
private:
    vector<long long> notes;   
    vector<int> values;        

public:
    ATM() {
        notes = vector<long long>(5, 0);
        values = {20, 50, 100, 200, 500};
    }

    void deposit(vector<int> banknotesCount) {
        for (int i = 0; i < 5; i++) {
            notes[i] += banknotesCount[i];
        }
    }

    vector<int> withdraw(int amount) {
        vector<int> used(5, 0);

       
        for (int i = 4; i >= 0; i--) {
            int val = values[i];
            long long take = min(notes[i], (long long)(amount / val));

            used[i] = (int)take;
            amount -= take * val;
        }

       
        if (amount != 0) {
            return {-1};
        }

        
        for (int i = 0; i < 5; i++) {
            notes[i] -= used[i];
        }

        return used;
    }
};

int main() {
    ATM atm;

    
    atm.deposit({0,0,1,2,1});  
    
    vector<int> res1 = atm.withdraw(600);
    for (int x : res1) cout << x << " ";
    cout << endl;

    atm.deposit({0,1,0,1,1});

    vector<int> res2 = atm.withdraw(600);
    for (int x : res2) cout << x << " ";
    cout << endl;

    vector<int> res3 = atm.withdraw(550);
    for (int x : res3) cout << x << " ";
    cout << endl;

    return 0;
}