#include <cv.h>
#include <highgui.h>

#include<iostream>
#include<fstream>
#include<algorithm>
using namespace std;

using namespace cv;

int main(int argc, char** argv)
{
    Mat img = imread("lena.bmp",0);  // read gray picture
    int pix;
    namedWindow("lena",CV_WINDOW_AUTOSIZE);
    fstream outfile("out.pgm",ios::out);
		outfile<<"P2"<<endl;
		outfile<<img.cols<<" "<<img.rows<<endl;
		outfile<<255<<endl;
//------------------------------ 彩图中值滤波 ---------------------------------//
    //medianBlur(src,img,9);  // 中值滤波
    for (int row = 0; row < img.rows; row++)
    {
        for (int col = 0; col < img.cols; col++)
        {
            /* 注意 Mat::at 函数是个模板函数, 需要指明参数类型, 因为这张图是具有红蓝绿三通道的图,
               所以它的参数类型可以传递一个 Vec3b, 这是一个存放 3 个 uchar 数据的 Vec(向量). 这里
               提供了索引重载, [2]表示的是返回第三个通道, 在这里是 Red 通道, 第一个通道(Blue)用[0]返回 */
            //if(img.at<Vec3b>(row, col)[0] > 128)
            //img.at<Vec3b>(row, col) = Vec3b(255, 255, 255);
            
            pix = int(img.at<uchar>(row, col));

						outfile<<pix;
						if(col == img.cols-1) outfile<<endl;
						else outfile<<" ";
        }
    }

		outfile.close();
    imshow("lena",img);
    waitKey(0);
 
    return 0;
}
