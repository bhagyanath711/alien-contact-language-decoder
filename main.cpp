
#include <iostream>
#include <string>
using namespace std;

int main()
{
    const int PATTERN_COUNT = 4;

    // Sample alien patterns and meanings
    string alienPatterns[PATTERN_COUNT] = {
        "101", "011", "110", "001"
    };

    string meanings[PATTERN_COUNT] = {
        "HELLO", "EARTH", "FRIEND", "DANGER"
    };

    string signal;

    cout << "===== ALIEN CONTACT LANGUAGE DECODER =====\n";
    cout << "Enter signal tokens separated by spaces: ";

    getline(cin, signal);

    if (signal.empty())
    {
        cout << "No signal entered." << endl;
        return 0;
    }

    cout << "\nDecoded message: ";

    // Read one space-separated token at a time
    string token = "";

    for (int i = 0; i <= (int)signal.length(); i++)
    {
        if (i == (int)signal.length() || signal[i] == ' ')
        {
            if (!token.empty())
            {
                bool matchFound = false;

                for (int j = 0; j < PATTERN_COUNT; j++)
                {
                    if (token == alienPatterns[j])
                    {
                        cout << meanings[j] << " ";
                        matchFound = true;
                        break;
                    }
                }

                if (!matchFound)
                {
                    cout << "[UNKNOWN:" << token << "] ";
                }

                token = "";
            }
        }
        else
        {
            token += signal[i];
        }
    }

    cout << endl;

    return 0;
}
