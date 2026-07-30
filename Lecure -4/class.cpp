#include <iostream>
using namespace std;

class Box
{
public:
    float height ;
    float weight;
    float dept;

    float getVolume()
    {
        return height * weight * dept;
    }
};
int main()
{
    Box b1;
    b1.height = 0.2;
    b1.weight = 1.4;
    b1.dept = 2.5;

    cout << b1.height << endl;
    cout << b1.weight << endl;
    cout << b1.dept << endl;
    cout << b1.getVolume();
}