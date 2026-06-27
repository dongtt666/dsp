#include <cv.h>
#include <highgui.h>

#include <cstdio>
#include <iostream>

using namespace cv;

int main( int argc, char** argv )
{

    double alpha = 0.5;
    double beta;
    double input;
    Mat src1, src2, dst;

    /// Ask the user enter alpha
    std::cout<<" Simple LinearBlender "<<std::endl;
    std::cout<<"-----------------------"<<std::endl;
    std::cout<<"*Enter alpha [0-1]:";
    std::cin>>input;

    /// We use the alpha provided by the useriff it is between 0 and 1

    if( alpha >= 0 && alpha <= 1)
    { alpha = input; }
    /// Read image ( same size, same type )

    src1 =imread("top.jpg");
    src2 =imread("box_in_scene.png");

    if( !src1.data ) { printf("Errorloading src1 \n"); return -1; }
    if( !src2.data ) { printf("Errorloading src2 \n"); return -1; }

    /// Create Windows
    namedWindow("Linear Blend", 1);
    beta = ( 1.0 - alpha );
    addWeighted( src1, alpha, src2, beta, 0.0,dst);
    imshow( "Linear Blend", dst );
    waitKey(0);

    return 0;
}
