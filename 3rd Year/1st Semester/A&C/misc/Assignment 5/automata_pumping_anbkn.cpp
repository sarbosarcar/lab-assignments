/*
 * Implementation of the pumping lemma algorithm
 * a^n b^(kn)
 */

 #include <iostream>
 #include <string>
 
 using namespace std;
 
 bool isValid(const string& s, int k) {
     int counta = 0, countb = 0, valid = 1;
     for (int i = 0; i < s.length(); i++) {
         if (i != s.length() - 1 && s[i] == 'b' && s[i+1]=='a') {
             valid = 0;
             break;
         }
         if (s[i] == 'a') counta++;
         else countb++;
     }
     if (counta * k != countb) valid = 0;
     if (!valid) return false;
     return true;
 }
 
 bool violates(const string& s, int p, int _k) {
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
                 if (!isValid(pumped, _k)) {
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
     int p, k;
     cout << "Enter input string s: ";
     cin >> input;
     cout << "Enter k: ";
     cin >> k;
     p = input.length()/2;
     cout << "pumping length (p): " << p << endl;
     if (isValid(input, k)) {
         if (violates(input, p, k)) {
             cout << "Pumping lemma violated: language is not regular." << endl;
         } else {
             cout << "No violation detected with given pumping length." << endl;
         }
     } else {
         cout << "Input string is not in the form a^nb^(kn)." << endl;
     }
     return 0;
 }