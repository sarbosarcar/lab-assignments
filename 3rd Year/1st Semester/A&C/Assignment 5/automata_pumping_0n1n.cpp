/*
 * Implementation of the pumping lemma algorithm
 */

 #include <iostream>
 #include <string>
 
 using namespace std;
 
 bool isValid(const string& s) {
     int i = 0, n = s.size();
     while (i < n && s[i] == '0') i++;
     int count0 = i;
     while (i < n && s[i] == '1') i++;
     int count1 = i - count0;
     return i == n && count0 == count1 && count0 > 0;
 }
 
 bool violates(const string& s, int p) {
     int len = s.length();
     if (len < p + 1) return false;
     for (int i = 1; i <= p; ++i) {
         string x = s.substr(0, i);
         for (int j = 1; j <= p - i; ++j) {
             string y = s.substr(i, j);
             if (y.empty()) continue;
             string z = s.substr(i + j);
             for (int n = 2; n <= 5; ++n) {
                 string pumped = x;
                 for (int k = 0; k < n; ++k) pumped += y;
                 pumped += z;
                 if (!isValid(pumped)) {
             cout << "x: " << x << endl;
             cout << "y: " << y << endl;
             cout << "z: " << z << endl;
             cout << "i: " << n << endl;
             cout << "x(y^i)z: " << pumped << endl;
             return true;
         }
             }
         }
     }
     return false;
 }
 
 int main() {
     string input;
     int p;
     cout << "Enter input string s: ";
     cin >> input;
     p = input.length()/2;
     cout << "pumping length (p): " << p << endl;
     if (isValid(input)) {
         if (violates(input, p)) {
             cout << "Pumping lemma violated: language is not regular." << endl;
         } else {
             cout << "No violation detected with given pumping length." << endl;
         }
     } else {
         cout << "Input string is not in the form 0^n1^n." << endl;
     }
     return 0;
 }