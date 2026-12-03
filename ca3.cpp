#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// ------------------------------------------------------------
// Signal: stores an incoming signal.
// CA-3 requirement: overload + to combine two Signal objects.
// ------------------------------------------------------------
class Signal
{
private:
    string data;

public:
    Signal() : data("") {}
    Signal(const string& value) : data(value) {}

    string getData() const
    {
        return data;
    }

    Signal operator+(const Signal& other) const
    {
        if (data.empty()) return other;
        if (other.data.empty()) return *this;

        // The pipe character is a neutral separator between segments.
        return Signal(data + " | " + other.data);
    }
};

// ------------------------------------------------------------
// Symbol: one alien code and its human-readable meaning.
// ------------------------------------------------------------
class Symbol
{
private:
    string alienCode;
    string meaning;

public:
    Symbol() : alienCode(""), meaning("") {}
    Symbol(const string& code, const string& text)
        : alienCode(code), meaning(text) {}

    string getCode() const { return alienCode; }
    string getMeaning() const { return meaning; }
};

// ------------------------------------------------------------
// Decoder: encapsulates the dictionary inherited from CA-2.
// A fixed array is used; STL map is reserved for CA-4.
// ------------------------------------------------------------
class Decoder
{
private:
    static const int MAX_SYMBOLS = 16;
    Symbol dictionary[MAX_SYMBOLS];
    int count;

public:
    Decoder() : count(0) {}

    bool addSymbol(const string& code, const string& meaning)
    {
        if (count >= MAX_SYMBOLS || code.empty())
            return false;

        for (int i = 0; i < count; ++i)
        {
            if (dictionary[i].getCode() == code)
                return false;
        }

        dictionary[count] = Symbol(code, meaning);
        ++count;
        return true;
    }

    string translateToken(const string& token) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (dictionary[i].getCode() == token)
                return dictionary[i].getMeaning();
        }
        return "[UNKNOWN:" + token + "]";
    }
};

// ------------------------------------------------------------
// Abstract base class: common interface for alien languages.
// The virtual destructor supports safe polymorphic use.
// ------------------------------------------------------------
class AlienLanguage
{
public:
    virtual string translate(const Signal& signal,
                             const Decoder& decoder) const = 0;

    virtual string languageName() const = 0;

    virtual ~AlienLanguage() {}
};

// ------------------------------------------------------------
// BinaryLanguage: accepts tokens containing only 0 and 1.
// Tokens may be separated by spaces or the pipe separator.
// ------------------------------------------------------------
class BinaryLanguage : public AlienLanguage
{
public:
    string languageName() const override
    {
        return "Binary Alien Language";
    }

    string translate(const Signal& signal,
                     const Decoder& decoder) const override
    {
        string normalized = signal.getData();
        for (char& ch : normalized)
        {
            if (ch == '|') ch = ' ';
        }

        istringstream input(normalized);
        string token;
        string output;

        while (input >> token)
        {
            bool valid = true;
            for (char ch : token)
            {
                if (ch != '0' && ch != '1')
                {
                    valid = false;
                    break;
                }
            }

            if (!output.empty()) output += " ";
            if (valid)
                output += decoder.translateToken(token);
            else
                output += "[INVALID-BINARY:" + token + "]";
        }

        return output.empty() ? "No signal entered." : output;
    }
};

// ------------------------------------------------------------
// PulseLanguage: accepts tokens containing dots and dashes.
// Tokens may be separated by spaces or the pipe separator.
// ------------------------------------------------------------
class PulseLanguage : public AlienLanguage
{
public:
    string languageName() const override
    {
        return "Pulse Alien Language";
    }

    string translate(const Signal& signal,
                     const Decoder& decoder) const override
    {
        string normalized = signal.getData();
        for (char& ch : normalized)
        {
            if (ch == '|') ch = ' ';
        }

        istringstream input(normalized);
        string token;
        string output;

        while (input >> token)
        {
            bool valid = true;
            for (char ch : token)
            {
                if (ch != '.' && ch != '-')
                {
                    valid = false;
                    break;
                }
            }

            if (!output.empty()) output += " ";
            if (valid)
                output += decoder.translateToken(token);
            else
                output += "[INVALID-PULSE:" + token + "]";
        }

        return output.empty() ? "No signal entered." : output;
    }
};

int main()
{
    Decoder decoder;

    // Illustrative entries for demonstration.
    // Binary code dictionary:
    decoder.addSymbol("101", "HELLO");
    decoder.addSymbol("011", "EARTH");
    decoder.addSymbol("110", "FRIEND");
    decoder.addSymbol("001", "DANGER");

    // Pulse code dictionary:
    decoder.addSymbol(".-", "HELLO");
    decoder.addSymbol("--.", "EARTH");
    decoder.addSymbol("-..", "FRIEND");
    decoder.addSymbol("...", "DANGER");

    BinaryLanguage binary;
    PulseLanguage pulse;

    cout << "===== ALIEN CONTACT LANGUAGE DECODER : CA-3 =====\n";
    cout << "1. Binary Alien Language\n";
    cout << "2. Pulse Alien Language\n";
    cout << "Choose language type: ";

    int choice;
    if (!(cin >> choice))
    {
        cout << "Invalid menu input.\n";
        return 1;
    }
    cin.ignore(10000, '\n');

    // Base-class pointer demonstrates runtime polymorphism.
    AlienLanguage* selectedLanguage = nullptr;

    if (choice == 1)
        selectedLanguage = &binary;
    else if (choice == 2)
        selectedLanguage = &pulse;
    else
    {
        cout << "Invalid language selection.\n";
        return 1;
    }

    string firstText, secondText;
    cout << "Enter first signal segment: ";
    getline(cin, firstText);
    cout << "Enter second signal segment: ";
    getline(cin, secondText);

    Signal firstSignal(firstText);
    Signal secondSignal(secondText);

    // Calls overloaded operator+ to combine the two signals.
    Signal combinedSignal = firstSignal + secondSignal;

    cout << "\nSelected language: "
         << selectedLanguage->languageName() << '\n';
    cout << "Combined signal: " << combinedSignal.getData() << '\n';
    cout << "Decoded message: "
         << selectedLanguage->translate(combinedSignal, decoder)
         << '\n';

    return 0;
}