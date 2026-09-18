/*
 * DFA to accept multiples of 6
 */
#include <iostream>

using namespace std;

class Machine {
	int* Q;
	int q;
	int* F;
	int* S;
	
	int table[6][2] = {
		{0,1}, {2,3}, {4,5}, {0,1}, {2,3}, {4,5}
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
				i = c - '0';
				cout << curr << "  |  ";
				next = delta(curr, i);
				cout << next << endl;
				curr = next;
			}
			if (this->contains(F, curr)) {
				cout << "Accepted since remainder is 0!\n";
				return 1;
			}
			else {
				cout << "Not accepted since remainder is " << next << endl;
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
cout << x << endl;
	return x;
}

int main() {
	cout << "\t\tOnly accept multiples of 6\n";
	cout << "\t\t6 0 1 0 2\n";
	cout << "\t\tOnly accept non-multiples of 6\n";
	cout << "\t\t6 0 5 5 4 3 2 1 2\n\n";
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
