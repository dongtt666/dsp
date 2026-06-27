#include <cv.h>
#include <highgui.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

#define MAX_CORNERS 100

void CornerDetect();

void process();
void find_obj();
void PicConv(const char* filename);
int HoughTest(const char* filename);

int main(int argc, char** argv)
{
    //process();
    //CornerDetect();
    PicConv("lena.jpg");
    //HoughTest("box.png");
    
    return 0;
}

void PicConv(const char* filename)
{
    IplImage* src, *dst, src_f;
    
    float g[9] = {
        1.0f/16,2.0f/16,1.0f/16,
        2.0f/16,4.0f/16,2.0f/16,
        1.0f/16,2.0f/16,1.0f/16
    };  //高斯低通滤波核
	float k[9] = {
        -1.0, -1.0, -1.0,
        -1.0,  8.0, -1.0,
        -1.0, -1.0, -1.0
    };  //边缘检测核
    
    float gs[7*7] = {
        0.00000067, 0.00002292, 0.00019117, 0.00038771, 0.00019117, 0.00002292, 0.00000067,
        0.00002292, 0.00078633, 0.00655965, 0.01330373, 0.00655965, 0.00078633, 0.00002292,
        0.00019117, 0.00655965, 0.05472157, 0.11098164, 0.05472157, 0.00655965, 0.00019117,
        0.00038771, 0.01330373, 0.11098164, 0.22508352, 0.11098164, 0.01330373, 0.00038771,
        0.00019117, 0.00655965, 0.05472157, 0.11098164, 0.05472157, 0.00655965, 0.00019117,
        0.00002292, 0.00078633, 0.00655965, 0.01330373, 0.00655965, 0.00078633, 0.00002292,
        0.00000067, 0.00002292, 0.00019117, 0.00038771, 0.00019117, 0.00002292, 0.00000067
    };  //高斯滤波核
    
	CvMat km = cvMat( 3, 3, CV_32FC1, g);  //构造单通道浮点矩阵，将图像IplImage结构转换为图像数组
	//CvMat km = cvMat( 7, 7, CV_32FC1, gs);
	
	src = cvLoadImage(filename);
	dst = cvCreateImage( cvGetSize(src), IPL_DEPTH_8U, 3 );
	cvNamedWindow( "src", 0 );
	cvShowImage( "src", src );
	cvNamedWindow( "Filtering", 0 );
	cvFilter2D( src, dst, &km, cvPoint( -1, -1 ) );  //设参考点为核的中心
	cvShowImage( "Filtering", dst );
	cvWaitKey(0);
	cvReleaseImage( &src );
	cvReleaseImage( &dst );
}

int HoughTest(const char* filename)
{
    IplImage* src;
    //if( argc == 2 && (src=cvLoadImage(argv[1], 0))!= 0)   // if use 0, it will convert src to gray image,then  call cvCvtColor function will throw an exception at opencv2.3
    if((src=cvLoadImage(filename)) != 0 )
    {
        IplImage* dst = cvCreateImage( cvGetSize(src), 8, 1 );
        IplImage* color_dst = cvCreateImage( cvGetSize(src), 8, 3 );
        CvMemStorage* storage = cvCreateMemStorage(0);
        CvSeq* lines = 0;
        int i;
    	IplImage* src1=cvCreateImage(cvSize(src->width,src->height),IPL_DEPTH_8U,1);

    	cvCvtColor(src, src1, CV_BGR2GRAY);
        cvCanny( src1, dst, 50, 200, 3 );

        cvCvtColor( dst, color_dst, CV_GRAY2BGR );

        lines = cvHoughLines2( dst, storage, CV_HOUGH_PROBABILISTIC, 1, CV_PI/180, 80, 30, 10 );
        for( i = 0; i < lines->total; i++ )
        {
            CvPoint* line = (CvPoint*)cvGetSeqElem(lines,i);
            cvLine( color_dst, line[0], line[1], CV_RGB(255,0,0), 3, 8 );
        }
        
        cvNamedWindow( "Source", 1 );
        cvShowImage( "Source", src );

        cvNamedWindow( "Hough", 1 );
        cvShowImage( "Hough", color_dst );

        cvWaitKey(0);
    }
}

void CornerDetect()
{
    int cornersCount=MAX_CORNERS;//得到的角点数目
    CvPoint2D32f corners[MAX_CORNERS];//输出角点集合
    IplImage *srcImage = 0,*grayImage = 0,*corners1 = 0,*corners2 = 0;
    int i;
    CvScalar color = CV_RGB(255,0,0);
    char *filename = "lena.jpg";
    cvNamedWindow("image",1);

    //Load the image to be processed
    srcImage = cvLoadImage(filename,1);
    grayImage = cvCreateImage(cvGetSize(srcImage),IPL_DEPTH_8U,1);

    //copy the source image to copy image after converting the format
    //复制并转为灰度图像
    cvCvtColor(srcImage,grayImage,CV_BGR2GRAY);

    //create empty images os same size as the copied images
    //两幅临时32位浮点图像，cvGoodFeaturesToTrack会用到
    corners1 = cvCreateImage(cvGetSize(srcImage),IPL_DEPTH_32F,1);
    corners2 = cvCreateImage(cvGetSize(srcImage),IPL_DEPTH_32F,1);

    cvGoodFeaturesToTrack(grayImage,corners1,
                        corners2,corners,
                        &cornersCount,0.05,
                        30,//角点的最小距离是30
                        0,//整个图像
                        3,0,0.4);
    //默认值
    printf("num corners found: %d\n",cornersCount);

    //开始画出每个点
    if (cornersCount>0)
    {
        for (i=0;i<cornersCount;i++)
        {
            cvCircle(srcImage,cvPoint((int)(corners[i].x),(int)(corners[i].y)),
                     2,color,2,CV_AA,0);
        }
    }

    cvShowImage("image",srcImage);
    //cvSaveImage("imagedst.png",srcImage);

    cvReleaseImage(&srcImage);
    cvReleaseImage(&grayImage);
    cvReleaseImage(&corners1);
    cvReleaseImage(&corners2);

    cvWaitKey(0);
}

void process()
{
    const char* object_filename = "box.png";
    const char* scene_filename = "box_in_scene.png";

    cvNamedWindow("Object", 1);
    cvNamedWindow("Object Correspond", 1);
    
    // tmp=cvGet2D(img,i,j).val[0];
    // cvSet2D(img, i, j, pixel);
    
    static CvScalar colors[] =
    {
        {{0,0,255}},
        {{0,128,255}},
        {{0,255,255}},
        {{0,255,0}},
        {{255,128,0}},
        {{255,255,0}},
        {{255,0,0}},
        {{255,0,255}},
        {{255,255,255}}
    };

    IplImage* object = cvLoadImage( object_filename, CV_LOAD_IMAGE_GRAYSCALE );
    IplImage* image = cvLoadImage( scene_filename, CV_LOAD_IMAGE_GRAYSCALE );
    if( !object || !image )
    {
        printf("Can not load %s and/or %s\n"
            "Usage: find_obj [<object_filename> <scene_filename>]\n",
            object_filename, scene_filename );
        exit(-1);
    }
    IplImage* object_color = cvCreateImage(cvGetSize(object), 8, 3);
    cvCvtColor( object, object_color, CV_GRAY2BGR );
    

    IplImage* correspond = cvCreateImage( cvSize(image->width, object->height+image->height), 8, 1 );
    cvSetImageROI( correspond, cvRect( 0, 0, object->width, object->height ) );
    cvCopy( object, correspond );
    cvSetImageROI( correspond, cvRect( 0, object->height, correspond->width, correspond->height ) );
    cvCopy( image, correspond );
    cvResetImageROI( correspond );

    cvShowImage( "Object Correspond", correspond );
    cvShowImage( "Object", object_color );
    //
    cvWaitKey(0);

    cvDestroyWindow("Object");
    cvDestroyWindow("Object Correspond");
}



