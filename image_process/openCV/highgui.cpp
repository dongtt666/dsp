#include <cv.h>
#include <highgui.h>


#include<iostream>
using namespace std;

using namespace cv;

const int slider_max= 64;
int slider;
Mat img;
Mat result;

void colorReduce(Mat&,Mat&,int );
static void onTrackBar(int pos, void *);

int main(int argc, char** argv)
{
    slider = 0;
    img = imread("lena.bmp");
    
    namedWindow("lena",CV_WINDOW_AUTOSIZE);
    namedWindow("result",CV_WINDOW_AUTOSIZE);
    
    createTrackbar("CR","lena",&slider,slider_max,onTrackBar);
    onTrackBar(0,0);
    
    imshow("lena",img);
    imshow("result",img);
    
    waitKey(0);
 
    return 0;
}

void colorReduce(Mat& src,int div){
    int rows = src.rows;
    int cols = src.cols*src.channels();
    
    if (src.isContinuous()){
        cols = cols*rows;
        rows = 1;
    }
    
    for(int i=0;i<rows;i++){
        uchar* data = src.ptr<uchar>(i);
        
        for(int j=0;j<cols;j++){
            data[j] = data[j]/div*div+div/2;
        }
    }
}

void onTrackBar(int pos, void *){
    if (pos<=0){
        result = img;
    } else {
        colorReduce(result,pos);
    }
    imshow("result",result);
}

