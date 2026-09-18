#include <iostream>
#include <vector>

using namespace std;

class Machine {
    int* Q;
    int q;
    int* F;
    int* S;
    
    vector<vector<int>> table;

    int delta(int state, int ip) {
        return table[state][ip]; 
    }        
    
public:
    Machine(int Q[], int q, int F[], int S[], vector<vector<int>> table) {
        this->q = q;
        this->Q = Q;
        this->F = F;
        this->S = S;
        this->table = table;
    }

    int contains(int *F, int c) {
        for (int i = 0; i < sizeof(F) / sizeof(int); i++) {
            if (F[i] == c) return 1;
        }
        return 0;
    }

    int process(int s) {
        int curr = q;
        int i;
        int next;
        int f = 0;
        
        for (char c : to_string(s)) {
            if (f == 0) {f = 1; continue;}
            i = c - '0';
            cout << curr << "  |  ";
            next = delta(curr, i);
            cout << next << endl;
            curr = next;
        }
        if (this->contains(F, curr)) {
            cout << "Accepted since remainder is 0!\n";
            return 1;
        } else {
            cout << "Not accepted since remainder is " << next << endl;
            return 0;
        }
    }
};

int input(string s) {
    int x = 1;
    for (char c : s) {
        x *= 10;
        if (c == '0') x += 0;
        else x += 1;
    }
    //cout << x << endl;
    return x;
}

int main() {
    cout << "\t\tOnly accept numbers not divisible by 2,3,5,7\n";
    
    vector<vector<int>> table_2 = {
        {0, 1}, {0, 1}
    };
    vector<vector<int>> table_3 = {
        {0, 1}, {2, 0}, {1, 2}
    };
    vector<vector<int>> table_5 = {
        {0, 1}, {2, 3}, {4, 0}, {1, 2}, {3, 4}
    };
    vector<vector<int>> table_7 = {
        {0, 1}, {2, 3}, {4, 5}, {6, 0}, {1, 2}, {3, 4}, {5, 6}
    };
    
    int Q_2[] = {0, 1};
    int Q_3[] = {0, 1, 2};
    int Q_5[] = {0, 1, 2, 3, 4};
    int Q_7[] = {0, 1, 2, 3, 4, 5, 6};

    int F[] = {0};

    int S[] = {0, 1};
    
    cout << "Enter input string: ";
    string s;
    cin >> s;

    int num = input(s);
    Machine M2(Q_2, 0, F, S, table_2);
    Machine M3(Q_3, 0, F, S, table_3);
    Machine M5(Q_5, 0, F, S, table_5);
    Machine M7(Q_7, 0, F, S, table_7);

    cout << "Checking for divisibility by 2\n";
    int f=0;
    if (M2.process(num)) {
	f=1;
        cout << "Divisible by 2\n";
    } else {
	cout << "Checking for divisibility by 3\n";
	if (M3.process(num)) {
		f=1;
		cout << "Divisible by 3\n";
	}
	else {
	cout << "Checking for divisibility by 5\n";
    	if (M5.process(num)) {   
		f=1;
		cout << "Divisible by 5\n";
	}
	else {
	cout << "Checking for divisibility by 7\n";
	if (M7.process(num)) {
	f=1;
	cout << "Divisible by 7\n";
	}
	
	}
	}
	}
	if (f==0) {
		cout << "It is prime (not divisible by 2,3,5,7)\n";
	}
	else {
		cout << "Not prime (divisible by 2,3,5,7)\n";
	}
}

