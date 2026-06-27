#include <cv.h>
#include <highgui.h>

#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include<iostream>
#include<algorithm>
using namespace std;

using namespace cv;

int main()
{
		//Mat src = imread("lena.bmp");
		Mat img;
		int R[10],G[10],B[10];
		//int pix[10];
    img = imread("lenan.bmp");  // read gray picture
    namedWindow("lena",CV_WINDOW_AUTOSIZE);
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
            int cnt = 0;
           	for(int i=-1;i<2;i++)
							for(int j=-1;j<2;j++)
							{
								R[cnt] = img.at<Vec3b>(row+i, col+j)[0];
								G[cnt] = img.at<Vec3b>(row+i, col+j)[1];
								B[cnt] = img.at<Vec3b>(row+i, col+j)[2];
								cnt++;
							}

            sort(R,R+cnt);
            sort(G,G+cnt);
            sort(B,B+cnt);
            img.at<Vec3b>(row, col) = Vec3b(R[4], G[4], B[4]);
        }
    }
		imwrite("result.bmp",img);

		
//----------------------------- 灰度图中值滤波 ----------------------------------//
		//medianBlur(src,img,9);  // 中值滤波
//    for (int row = 1; row < img.rows-1; row++)
//    {
//        for (int col = 1; col < img.cols-1; col++)
//        {
//            /* 注意 Mat::at 函数是个模板函数, 需要指明参数类型, 因为这张图是具有红蓝绿三通道的图,
//               所以它的参数类型可以传递一个 Vec3b, 这是一个存放 3 个 uchar 数据的 Vec(向量). 这里
//               提供了索引重载, [2]表示的是返回第三个通道, 在这里是 Red 通道, 第一个通道(Blue)用[0]返回 */
//            //if(img.at<Vec3b>(row, col)[0] > 128)
//            //img.at<Vec3b>(row, col) = Vec3b(255, 255, 255);
//						int cnt=0;
//						for(int i=-1;i<2;i++)
//							for(int j=-1;j<2;j++)
//							{
//								pix[cnt++] = img.at<uchar>(row+i, col+j);
//							}
//            sort(pix,pix+cnt);
//
//            img.at<uchar>(row, col) = pix[4];
//        }
//    }
    
		//imshow("lena",src);
    imshow("lena",img);
    waitKey(0);
 
    return 0;
}
