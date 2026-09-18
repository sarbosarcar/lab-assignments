/*
 * DFA to perform regular operations
 */
#include <iostream>
#include <vector>

using namespace std;

class Machine {
	vector<int> Q;
	int q;
	vector<int> F;
	vector<int> S;
	
	vector<vector<int>> table;	
	
	int delta(int state, int ip) {
		return table[state][ip]; 
	}		
		
	public:
		Machine(vector<int> &Q, int q, vector<int> &F, vector<int> &S, vector<vector<int>> &table) {
			this->q = q;
			this->Q = Q;
			this->F = F;
			this->S = S;
			this->table = table;
		}

		int contains(vector<int> &F, int c) {
			for (int i=0; i<F.size(); i++) {
				if (F[i] == c) return 1;
			}
			return 0;
		}

		int process(int s, int disp=1) {
			int curr = q;
			int i;
			int next;
			int f=0;
			
			for (char c : to_string(s)) {
				if (f==0) {f=1; continue;}
				i = c - '0';
				if (disp) cout << curr << "  |  ";
				next = delta(curr, i);
				if (disp) cout << next << endl;
				curr = next;
			}
			if (this->contains(F, curr)) {
				if (disp) cout << "Accepted input!\n";
				return 1;
			}
			else {
				if (disp) cout << "Rejected input\n";
				return 0;
			}
		}
};

int input(string s) {
	int x = 1;
	for (char c: s) {
		x*=10;
		if (c=='0') x += 0;
		else x+=1;
	}
//cout << x << endl;
	return x;
}

int main() {
	cout << "\t\tA = {w | w is divisible by 2}\n";
	cout << "\t\tB = {w | w is divisible by 3}\n";
	int n = 2;
	vector<int> Q_A = {0, 1}, Q_B = {0, 1, 2};
	int q = 0;
	vector<int> F_A = {0}, F_B = {1};
	vector<int> S = {0,1};

	vector<vector<int>> table_A = {
		{0, 1}, {0, 1}
	};	
	vector<vector<int>> table_B = {
		{0, 1}, {2, 0}, {1, 2}
	};
		
	Machine M_A(Q_A, q, F_A, S, table_A);
	Machine M_B(Q_B, q, F_A, S, table_B);
	cout << "Enter input string: ";
	string s;
	cin >> s;
	cout << "Checking for A U B:\n";
	cout << "Checking with A:\n";
	int f = 0;
	if (M_A.process(input(s))) {
		cout << "Accepted by A hence accepted by A U B\n";
		f=1;
	}
	else {
		cout << "Checking with B:\n";
		M_B.process(input(s));
		cout << "Accepted by B hence accepted by A U B\n";
		f=1;
	}
	if (!f) cout << "Rejected since it is neither accepted by A nor by B\n";

	cout << "Checking for A o B:\n";
	int fl=0;
	for (int i=1; i<s.length()-1; i++) {
		if (M_A.process(input(s.substr(0, i)), 0) && 
		    M_B.process(input(s.substr(i, s.length()-i)), 0)) {
			cout << "Checking " << s.substr(0,i) << " in A and " << s.substr(i) << " in B:\n";
			M_A.process(input(s.substr(0, i)), 0);
                    M_B.process(input(s.substr(i, s.length()-i)), 0);
			cout << "Accepted since " << s.substr(0, i) << " is in A and " << s.substr(i, s.length()-i) << " is in B\n";
			fl=1;
			break;
		}
	}
	if (!fl) cout << "Rejected for A o B\n";
	cout << "Checking for A*:\n";
if (s.empty()) {
    cout << "Accepted since the string is empty, and A* accepts empty string\n";
} else {
    bool accepted = false;
    for (int len = 1; len <= s.length(); len++) {
        string candidate = s.substr(0, len); 
        if (M_A.process(input(candidate), 0)) {
            bool is_repeated = true;
            for (int i = 0; i < s.length(); i += len) {
                string part = s.substr(i, len);
                if (part != candidate || !M_A.process(input(part), 0)) {
                    is_repeated = false;
                    break;
                }
            }
            if (is_repeated) {
                cout << "Accepted since the string \"" << s << "\" is a repetition of \"" << candidate << "\" in A* :\n";
		M_A.process(input(candidate));
                accepted = true;
                break;
            }
        }
    }

    if (!accepted) {
        cout << "Not accepted by A*\n";
    }
}
}
