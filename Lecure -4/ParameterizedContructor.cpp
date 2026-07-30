#include <iostream>
using namespace std;

class Box
{
public:
    float height;
    float weight;
    float dept;

    Box(float h, float w, float d)
    {
        height = h;
        weight = w;
        dept = d;
    }

    float getVolume()
    {
        return height * weight * dept;
    }
};

int main () {
    Box b1(0.2, 1.4, 2.5);
    cout << b1.height << endl;
    cout << b1.weight << endl;
    cout << b1.dept << endl;
    cout << b1.getVolume();
}