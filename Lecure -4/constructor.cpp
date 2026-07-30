#include <iostream>
using namespace std;
class Box
{

private:
    float height;
    float weight;
    float dept;

public:
    Box()
    {
        cout << "Constructor called" << endl;
        height = 5;
        weight = 10;
        dept = 15;

        cout << "Height : " << height << endl;
        cout << "Weight : " << weight << endl;
        cout << "Dept : " << dept << endl;
    }
};

int main()
{
    Box mybox;
}