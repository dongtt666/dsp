#include "cxcore.h"
#include "highgui.h"
#include<stdio.h>

int main()
{

	IplImage* img = cvLoadImage( "lena.jpg", 1);//三通道图像
	int total= img->height*img->width;
	int cluster_num = 2;
	CvMat *row = cvCreateMat( img->height,img->width,CV_32FC3 );
	cvConvert(img,row);//转一下类型！
	CvMat *clusters = cvCreateMat( total, 1, CV_32SC1 );
	cvReshape(row,row,0,total);//修改矩阵的形状,每个数据一行，使row指向修改后的数据，不修改通道数
	cvKMeans2( row, cluster_num, clusters,cvTermCriteria( CV_TERMCRIT_EPS+CV_TERMCRIT_ITER, 10, 1.0 ));
	cvReshape(clusters,clusters,0,img->width);//聚类完的结果再reshape回来方便看

	CvScalar s;
	IplImage* resImg = cvCreateImage( cvSize(img->width,img->height), 8, 1 );//生成用来显示结果的图像
	//s=cvGet2D(img,i,j);

	for(int i=0;i<img->height;i++)
	{
		for (int j=0;j<img->width;j++)
		{
			if (clusters->data.i[i*img->width+j]==1)
			{
				s.val[0]=255;
				s.val[1]=255;
				s.val[2]=255;
				cvSet2D(resImg,i,j,s);//注意循环顺序
			}
			else
			{
				s.val[0]=0;
				s.val[1]=0;
				s.val[2]=0;
				cvSet2D(resImg,i,j,s);
			}
		}
	}
	cvShowImage( "original", img );
	cvShowImage( "clusters", resImg );

	int key = cvWaitKey(0);

	cvReleaseImage(&img);//记得释放内存
	cvReleaseImage (&resImg);
	cvReleaseMat(&row);
	cvReleaseMat(&clusters);
	
	return 0;
}
