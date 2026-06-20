#include <iostream>
#include <vector>
#include <stdexcept>
#include <ctime>
#include <cstdlib>
#include <cctype>

#include <unordered_map>

using namespace std;

constexpr short int number_of_digits{ 4 };
constexpr short int upper_limit{ 10 };

void init_digits(vector<char>& digits);
void get_chars(vector<char>& chars);
void check_input(vector<char>& digits, vector<char>& chars, short int& bulls, short int& cows);

int main() {
    vector<char> digits(number_of_digits);
    vector<char> chars(number_of_digits);
    
    char answer;
    do {
        short int bulls{ 0 }, cows{ 0 };
        unsigned int tries{ 1 };
        
        init_digits(digits);
        
        
         // <DEBUG>
         cout << "-- Secret chars: ";
         for (short int i{ 0 }; i < number_of_digits; i++) {
         cout << digits[i];
         }
         cout << " --" << endl;
         // </DEBUG>
        
        
        while(true) {
            cout << "Try to guess the 4 chars (0-9): ";
            
            try {
                get_chars(chars);
            } catch(runtime_error& e) {
                cerr << e.what() << endl;
                continue;
            }
            
            if (chars[0] == '-' && chars[1] == 'h') {
                cout << "The secret number is " << digits[0] << digits[1] << digits[2] << digits[3] << endl;
                continue;
            }

            check_input(digits, chars, bulls, cows);
            
            if (bulls == 4) {
                cout << "You win with " << tries << " tries!" << endl;
                break;
            }
            
            cout << bulls << " bulls and " << cows << " cows." << endl;
            tries++;
        }
        
        cout << endl << "Do you want to play again [y/N]? ";
        cin >> answer;
    } while(tolower(answer) == 'y');
    
    return 0;
}

void init_digits(vector<char>& digits) {
    srand(unsigned(time(NULL)));
    
    vector<bool> checks(10, false);
    for (short int i{ 0 }; i < number_of_digits; i++) {
        short int d = (rand() % upper_limit);
        
        if (checks[d]) {
            i--;
            continue; // Skip duplicated digit
        }
        
        digits[i] = '0' + d;
        checks[d] = true;
    }
}

void get_chars(vector<char>& chars) {
    vector<bool> checks(10, false);
    for (short int i{ 0 }; i < number_of_digits; i++) {
        char c;
        cin >> c;
        chars[i] = c;
        
        unsigned short d = c - '0';

        if (chars[0] == '-' && chars[1] == 'h') {
            return; // Special case for showing the secret number
        }

        if (d >= upper_limit) {
            continue;
        }

        if (checks[d]) {
            string s{c};
            s = "Error: digit \"" + s + "\" is duplicated!";
            throw runtime_error(s);
        }
        
        checks[d] = true;
    }
}

void check_input(vector<char>& digits, vector<char>& chars, short int& bulls, short int& cows) {
    bulls = cows = 0; // Double-checking initial value.
    
    unordered_map<char, int> digit_map;
    for (short int i{ 0 }; i < number_of_digits; i++) {
        digit_map[digits[i]] = i;
    }
    for (short int i{ 0 }; i < number_of_digits; i++) {
        auto it = digit_map.find(chars[i]);
        if (it != digit_map.end()) {
            if (it->second == i) {
                // iterator->first key, iterator->second value
                bulls++;
            } else {
                cows++;
            }
            digit_map.erase(it);
        }
    }
}
