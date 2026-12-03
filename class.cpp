#include <iostream>
using namespace std;
 class parent
  {
    protected:
        int number = 100;
 };
 class child : public parent
 {
public:
    void display()
    {
        cout << number;
    }
 };

int main()
{
    child c1;
    c1.display();

    return 0;
}