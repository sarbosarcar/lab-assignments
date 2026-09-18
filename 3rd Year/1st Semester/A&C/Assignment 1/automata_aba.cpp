/*
 * Write a CPP program to build a DFA that accepts 
 * a single input `aba`.
 */
#include <iostream>

using namespace std;

class Machine {
	int* Q;
	int q;
	int* F;
	int* S;
	
	int table[5][2] = {
		{1,4}, {4,2}, {3,4}, {4,4}, {4,4}
	};	
	
	int delta(int state, int ip) {
		return table[state][ip]; 
	}		
		
	public:
		Machine(int Q[], int q, int F[], int S[]) {
			this->q = q;
			this->Q = Q;
			this->F = F;
			this->S = S;
		}

		int contains(int *F, int c) {
			for (int i=0; i<sizeof(F)/sizeof(int); i++) {
				if (F[i] == c) return 1;
			}
			return 0;
		}

		int process(int s) {
			int curr = q;
			int i;
			int next;
			int f=0;
			
			for (char c : to_string(s)) {
				if (f==0) {f=1; continue;}
				//cout << "curr char " << c;
				i = c - '0';
				cout << curr << "  |  ";
				next = delta(curr, i);
				cout << next << endl;
				curr = next;
			}
			if (this->contains(F, curr)) {
				cout << "Accepted input!\n";
				return 1;
			}
			else {
				cout << "Rejected input\n";
				return 0;
			}
		}
	
		/*void transition_table() {
			int table[5][2] = {
			{1,4}, {4,2}, {3,4}, {4,4}, {4,4}
			};
			for (int i=0; i<5; i++) {
				cout << i << "\t|\t";
				for (int j=0; j<2; j++) {
					cout << i << "\t|\t" << table[i][j] ;
				}
			}
		}*/
};

int input(string s) {
	int x = 1;
	for (char c: s) {
		x*=10;
		if (c=='a' || c=='A') x += 0;
		else x+=1;
	}
cout << x << endl;
	return x;
}

int main() {
	cout << "\t\tOnly accept `aba`\n";
	cout << "\t\t 5  0  1  3  2\n";
	cout << "\t\tOnly reject `aba`\n";
	cout << "\t\t5 0 4 4 2 1 0 2\n\n";
	cout << "Enter number of states: ";
	int n;
	cin >> n;
	int Q[n];
	for (int i=0; i<n; i++) Q[i] = i;
	cout << "Enter initial state: ";
	int q; cin >> q;
	cout << "Enter number of final states: ";
	cin >> n;
	int F[n];
	for (int i=0; i<n; i++) {
		cout << "Enter final state " << i << ": ";
		int tmp; cin >> tmp;
		F[i] = tmp;
	}
	cout << "Enter number of inputs: ";
	cin >> n;
	int S[n];
	for (int i=0; i<n; i++) S[i] = i;
	Machine M(Q, q, F, S);
	cout << "Enter input string: ";
	string s;
	cin >> s;
	M.process(input(s));
}
