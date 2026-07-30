#include <iostream>
using namespace std;

class Box
{
public:
    float height =3;
    float weight = 4;
    float dept = 5;

    Box()
    {
        cout << "This is Default Constructor / Non - Parameterized Constructor" << endl;
    }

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

int main()
{
    Box myBox;
    Box b2(3, 23, 2);
    cout << "Height : " << b2.height << endl;
    cout << "Weight : " << b2.weight << endl;
    cout << "Dept : " << b2.dept << endl;
    cout << "Volume : " << b2.getVolume() << endl;

    cout << "Volume : " << myBox.getVolume();

}