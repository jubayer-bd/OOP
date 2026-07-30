#include <iostream>
using namespace std;

class Box
{
private:
    float height;
    float weight;
    float dept;

public:
    float getVolume(float h, float w, float d)
    {
        height = h;
        weight = w;
        dept = d;

        return height * weight * dept;
    }
    void display()
    {
        cout << "Height : " << height << endl;
        cout << "Weight : " << weight << endl;
        cout << "Dept : " << dept << endl;
    }
};

int main()
{

    Box mybox;
    float volume = mybox.getVolume(2, 4, 5);
    mybox.display();
    cout << "Volume : " << volume;
}
