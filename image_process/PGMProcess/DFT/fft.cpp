/*
 *  Author: Dong Taotao
 *  Version 1.0
 */
#include<iostream>
#include<string>
#include<fstream>
#include<cmath>
#include<algorithm>
using namespace std;

#define DOUBLE_PI   6.283185307179586476925286766559

const float pi = 3.14159;
int height=0,width=0,gmax;
int data[500][500],data_out[500][500];


// 快速傅里叶变换
// data 长度为 (2 * 2^n), data 的偶位为实数部分, data 的奇位为虚数部分
// isInverse表示是否为逆变换
void FFT(double * data, int n, bool isInverse = false)
{
    int mmax, m, j, step, i;
    double temp;
    double theta, sin_htheta, sin_theta, pwr, wr, wi, tempr, tempi;
    n = 2 * (1 << n);
    int nn = n >> 1;
    // 长度为1的傅里叶变换, 位置交换过程
    j = 1;
    for(i = 1; i < n; i += 2)
    {
        if(j > i)
        {
            temp = data[j - 1];
            data[j - 1] = data[i - 1];
            data[i - 1] = temp;
            data[j] = temp;
            data[j] = data[i];
            data[i] = temp;
        }
        // 相反的二进制加法
        m = nn;
        while(m >= 2 && j > m)
        {
            j -= m;
            m >>= 1;
        }
        j += m;
    }
    // Danielson - Lanczos 引理应用
    mmax = 2;
    while(n > mmax)
    {
        step = mmax << 1;
        theta = DOUBLE_PI / mmax;
        if(isInverse)
        {
            theta = -theta;
        }
        sin_htheta = sin(0.5 * theta);
        sin_theta = sin(theta);
        pwr = -2.0 * sin_htheta * sin_htheta;
        wr = 1.0;
        wi = 0.0;
        for(m = 1; m < mmax; m += 2)
        {
            for(i = m; i <= n; i += step)
            {
                j = i + mmax;
                tempr = wr * data[j - 1] - wi * data[j];
                tempi = wr * data[j] + wi * data[j - 1];
                data[j - 1] = data[i - 1] - tempr;
                data[j] = data[i] - tempi;
                data[i - 1] += tempr;
                data[i] += tempi;
            }
            sin_htheta = wr;
            wr = sin_htheta * pwr - wi * sin_theta + wr;
            wi = wi * pwr + sin_htheta * sin_theta + wi;
        }
        mmax = step;
    }
}

int FFT(int u,int v)
{
  float temp=0,complexV=0;

  for(int i=0;i<height;i++)
  {
		for(int j=0;j<width;j++)
		{
			complexV = 2*pi*(((float)u*i/(float)height)+((float)v*j/(float)width));
			temp += (float)data[i][j]*cos(complexV);//exp(-j*complexV);
			//data_out[i][j] = temp;
		}
  }
  
  return (int)temp;
}

int main (int argc, char *argv[])
{
	//int height,width,gmax;
	//int pix[10],data[500][500],data_out[500][500];
	string mark;
	char* filename = new char;
	fstream src,dst;
	
	dst.open("result.pgm",ios::out);
	
	cout<<"Please input the PGM file you want to deal:";
	cin>>filename;
	src.open(filename,ios::in);
	src>>mark>>height>>width>>gmax;
	cout<<"Type:"<<mark<<endl<<"Size:"<<height<<" "<<width<<endl;

	dst<<mark<<endl;
	dst<<height<<" "<<width<<endl<<gmax<<endl;

//Read PGM
	for(int i=0;i<height;i++)
		for(int j=0;j<width;j++)
		{
			src>>data[i][j];
			data_out[i][j] = data[i][j];
		}
		
//Processing PGM file
/************************ processing *****************************/
	// Used for transform to picture
	//int count,Tm[3][3];
    int Px,Py,temp;

    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    		//data_out[i][j] = FFT(i,j);
    		temp = data[i][j];
    		if(temp>120) temp = 255;
    		else  temp = 1;
    		data_out[i][j] = temp;
    	}
    }

/********************* process finished **************************/

// Save PGM
	for(int i=0;i<height;i++)
	{
		dst<<data_out[i][0];
		for(int j=1;j<width;j++)
			dst<<" "<<data_out[i][j];
		dst<<endl;
	}

	src.close();
	dst.close();

	cout<<endl<<"Finished!"<<endl;

	return 0;
}

