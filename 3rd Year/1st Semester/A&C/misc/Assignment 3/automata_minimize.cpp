/*
 *  * Minimize a given automaton
 *   */
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

class Machine {
    vector<int> Q;
    int q;
    set<int> F;
    vector<int> S;

    vector<vector<int>> table = {
        {1,4}, {5,2}, {0,2}, {6,4}, {2,5}, {5,3}, {5,2}
    };

    int delta(int state, int ip) {
        return table[state][ip];
    }

public:
    Machine(vector<int> &Q, int q, vector<int> &F_vec, vector<int> &S) {
        this->q = q;
        this->Q = Q;
        this->S = S;
        for (int state : F_vec) {
            this->F.insert(state);
        }
    }

    void process() {
        cout << "State Transition Table: \n";
        for (int i=0; i<table.size(); i++) {
            cout << "State " << i << ": ";
            for (int j=0; j<table[0].size(); j++) {
                cout << table[i][j] << " ";
            }
            cout << endl;
        }
	int pi=0;
        vector<set<int>> partitions;
        set<int> non_final_states;

        set<int> final_states_set(F.begin(), F.end());
        if (!final_states_set.empty()) {
            partitions.push_back(final_states_set);
        }

        for (int state : Q) {
            if (F.find(state) == F.end()) {
                non_final_states.insert(state);
            }
        }
        if (!non_final_states.empty()) {
            partitions.push_back(non_final_states);
        }
	
	cout << "pi_" << pi << "\n";
	print(partitions);
	pi++;

        bool changed = true;
        while (changed) {
            changed = false;
            vector<set<int>> new_partitions;

            for (const auto& partition : partitions) {
                map<vector<int>, set<int>> split_groups;

                for (int state : partition) {
                    vector<int> key;
                    for (int ip : S) {
                        int next_state = delta(state, ip);
                        for (size_t i = 0; i < partitions.size(); ++i) {
                            if (partitions[i].count(next_state)) {
                                key.push_back(i);
                                break;
                            }
                        }
                    }
                    split_groups[key].insert(state);
                }

                for (const auto& group_pair : split_groups) {
                    new_partitions.push_back(group_pair.second);
                }
            }

            if (new_partitions.size() > partitions.size()) {
                changed = true;
                partitions = new_partitions;
		cout << "pi_" << pi << "\n";
		print(new_partitions);
            }
	    pi++;
        }
        
    }

    static void print(vector<set<int>> &v) {
        for (const auto& ve : v) {
            cout << "{ ";
            for (int i : ve) {
                cout << i << " ";
            }
            cout << "}" << endl;
        }
    }
};

int main() {
    cout << "\t\tMinimize a given DFA\nSample Input: 7 0 1 2\n";
    cout << "Enter number of states: ";
    int num_states;
    cin >> num_states;
    vector<int> Q(num_states);
    for (int i=0; i<num_states; i++) Q[i] = i;

    cout << "Enter initial state: ";
    int q_init; cin >> q_init;

    cout << "Enter number of final states: ";
    int num_final_states;
    cin >> num_final_states;
    vector<int> F(num_final_states);
    for (int i=0; i<num_final_states; i++) {
        cout << "Enter final state " << i+1 << ": ";
        int tmp; cin >> tmp;
        F[i] = tmp;
    }

    vector<int> S = {0, 1};

    Machine M(Q, q_init, F, S);
    M.process();

    return 0;
}
