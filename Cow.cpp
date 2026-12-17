#include "Cow.hpp"

#include <iostream>
using std::cout;
using std::endl;

Cow::Cow(string tongue, string fname, string eyes) : ASCIIPicture("./cows/" + fname + ".cow"), tongue(tongue), eyes(eyes)
{
}

Cow::~Cow() {}

void Cow::print(unsigned int left, char fill, unsigned int width)
{
    unsigned int cowWidth = getWidth();
    for (int i = 0; i < picture.size(); i++)
    {
        for (int j = 0; j < width - cowWidth - left; j++)
            cout << fill;
        for (int j = 0; j < picture[i].size(); j++)
            // *.cow file must include a $t substring which
            // will be replaced with given tongue chars
            if (j+1 < picture[i].size() && picture[i][j] == '$'
                && picture[i][j+1] == 't')
            {
                cout << tongue;
                j++;
            }
            // $e is replaced with given eyes chars
            else if (j+1 < picture[i].size() && picture[i][j] == '$'
                && picture[i][j+1] == 'e')
            {
                cout << eyes;
                j++;
            }
            else 
            {
                cout << picture[i][j];
            }

        for (int j = width - cowWidth - left + picture[i].size(); j < width; j++)
            cout << fill;
        cout << endl;
    }
    for (int i = 0; i < width; i++)
        cout << fill;
    cout << endl;
}
