/*
 * DFA to accept strings with third last digit = 1
 */
#include <iostream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

class Machine {
	int* Q;
	int q;
	int* F;
	int* S;
	
	static void pv(vector<int> v) {
		for (auto &num : v) {
			cout << num << " ";
		}
	}
	
	static void pvv(vector<vector<int>> vv) {
		for (auto &row : vv) {
			pv(row); cout << "\t";
		}
	}

	static void pm(map<vector<int>, vector<vector<int>>> m) {
		for (auto &it : m) {
			pv(it.first);
			cout << "\t";
			pvv(it.second);
			cout << endl;
		}
	}
		
	map<vector<int>, vector<vector<int>>> nfa = {
		{{0}, { {0}, {0,1}}},
		{{1}, {{2}, {2}}},
		{{2}, {{3}, {3}}},
		{{3}, {{-1},{-1}}
	}}, dfa;
			
	set<vector<int>> states;
	
	void update_v(vector<int>& v) { 
		v.erase(remove(v.begin(), v.end(), -1), v.end()); 
	}	

	vector<vector<int>> get_next(vector<int> curr) {
		vector<vector<int>> ret;
		for (int i=0 ;i<2; i++) {
			//ret.push_back(vector<int>());
			vector<int> tmp;
			for (int j=0; j<curr.size(); j++) {
				tmp.insert(tmp.end(), nfa[vector<int>({curr[j]})][i].begin(), nfa[vector<int>({curr[j]})][i].end());
			}
			this->update_v(tmp);

			ret.push_back(tmp);
		}
		//cout << "ret : \n"; pvv(ret); cout << endl;
		return ret;
	}
	
	void build_dfa() {
		// 1: copy first state
		dfa[vector<int>({q})] = nfa[vector<int>({q})]; 
		queue<vector<int>> qu;
		qu.push(nfa[vector<int>({q})][1]);
		states.insert(vector<int>({q}));
		// 2. for each new state, add a record
		while (!qu.empty()) {
			vector<int> st = qu.front();
			qu.pop();
			//pv(st); cout << endl << endl;
			if (states.find(st) == states.end()) {
				states.insert(st);
				vector<vector<int>> ret = get_next(st);
				dfa[st] = ret;
				for (auto &state : ret) qu.push(state);
			}
		}			
	}
	public:
		Machine(int Q[], int q, int F[], int S[]) {
			this->q = q;
			this->Q = Q;
			this->F = F;
			this->S = S;
		}
			
		void display_map() { 	
			cout << "Given NFA transition table: \n";
			pm(nfa);
			build_dfa();
			cout << "Constructed DFA transition table: \n";
			pm(dfa); 
		}
		
		int contains(int *F, int c) {
			for (int i=0; i<sizeof(F)/sizeof(int); i++) {
				if (F[i] == c) return 1;
			}
			return 0;
		}

		int v_contains(vector<int> v) {
			for (int& n : v) { 
				if (contains(F, n)) return 1;
			}
			return 0;
		}
		
		vector<int> delta(vector<int> st, int ip) {
			return dfa[st][ip];
		}

		int process(int s) {
			cout << "State Transition Sequence for given input:\n";
			vector<int> curr = vector<int>({q});
			int i;
			vector<int> next;
			int f=0;
			
			for (char c : to_string(s)) {
				if (f==0) {f=1; continue;}
				i = c - '0';
				pv(curr); cout << "  ==>>  ";
				next = delta(curr, i);
				pv(next); cout << endl;
				curr = next;
			}
			if (this->v_contains(curr)) {
				cout << "Accepted input!\n";
				return 1;
			}
			else {
				cout << "Rejected input\n";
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
	cout << "\t\tOnly accept strings with `1` as the 3rd last character\n";
	cout << "\t\t4 0 1 3 2\n";/*
	cout << "\t\tOnly accept non-multiples of 6\n";
	cout << "\t\t6 0 5 5 4 3 2 1 2\n\n";*/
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
	M.display_map();
	M.process(input(s));
}
