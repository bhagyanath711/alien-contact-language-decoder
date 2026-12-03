#include <iostream>
#include <string>
#include <sstream>
using namespace std;
class Symbol
{
private:
 string alienCode;
 string meaning;
public:
 Symbol() : alienCode(""), meaning("") {}
 void setSymbol(string code, string text)
 {
 alienCode = code;
 meaning = text;
 }
 string getCode() const { return alienCode; }
 string getMeaning() const { return meaning; }
};
class Signal
{
private:
 string signalData;
public:
 void setSignal(string data) { signalData = data; }
 string getSignal() const { return signalData; }
};
class Decoder
{
private:
 static const int MAX_SYMBOLS = 10;
 Symbol dictionary[MAX_SYMBOLS];
 int count;
public:
 Decoder() : count(0) {}
 bool addSymbol(string code, string meaning)
 {
 if (count >= MAX_SYMBOLS)
 return false;
 for (int i = 0; i < count; i++)
 if (dictionary[i].getCode() == code)
 return false;
 dictionary[count].setSymbol(code, meaning);
 count++;
 return true;
 }
 string translateToken(string token) const
 {
 for (int i = 0; i < count; i++)
 if (dictionary[i].getCode() == token)
 return dictionary[i].getMeaning();
 return "[UNKNOWN:" + token + "]";
 }
 string translateSignal(const Signal& incoming) const
 {
 stringstream input(incoming.getSignal());
 string token, decodedMessage;
 while (input >> token)
 {
 if (!decodedMessage.empty())
 decodedMessage += " ";
 decodedMessage += translateToken(token);
 }
 if (decodedMessage.empty())
 return "No signal entered.";
 return decodedMessage;
 }
};
int main()
{
 Signal incomingSignal;
 Decoder alienDecoder;
 // Illustrative dictionary entries; replace if required.
 alienDecoder.addSymbol("101", "HELLO");
 alienDecoder.addSymbol("011", "EARTH");
 alienDecoder.addSymbol("110", "FRIEND");
 alienDecoder.addSymbol("001", "DANGER");
 string receivedData;
 cout << "===== ALIEN CONTACT LANGUAGE DECODER =====" << endl;
 cout << "Enter signal tokens separated by spaces: ";
 getline(cin, receivedData);
 incomingSignal.setSignal(receivedData);
 cout << "\\nDecoded message: "
 << alienDecoder.translateSignal(incomingSignal) << endl;
 return 0;
}