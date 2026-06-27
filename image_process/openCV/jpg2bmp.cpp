#include <cv.h>
#include <highgui.h>

#include<iostream>
#include<fstream>
#include<string>
#include<algorithm>
using namespace std;

using namespace cv;

int main()
{
    string name;
    cin>>name;

    Mat img = imread((name+".jpg").c_str(),1);  // read gray picture
    namedWindow(name,CV_WINDOW_AUTOSIZE);
    imwrite((name+".bmp").c_str(),img);
    imshow(name,img);
    
    waitKey(0);
 
    return 0;
}
