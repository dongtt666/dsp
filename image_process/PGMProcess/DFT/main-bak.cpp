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

//#define pi acos(-1)
const float pi = 3.14159265359;
string mark;
int height=0,width=0,gmax;
int data[500][500],data_out[500][500];

// Read PGM file
void ReadPGM(const char* filename);
// Save PGM file
void SavePGM(const char* filename);
// Processing PGM file
void ProcessPGM();
// FFT
void FFT(int data[],int N);
// Reverse Matrix
void switchMatrix(int src[][500],int des[][500],int N,int M);

int main (int argc, char *argv[])
{
	char* filename = new char;
	cout<<"Please input the PGM file you want to deal:";
	cin>>filename;
	
	ReadPGM(filename);
	
	ProcessPGM();

    SavePGM("result.pgm");
	return 0;
}

//FFT
void FFT(int data[],int N)
{
    int temp[500];
    double COS=0,SIN=0,theta=0;
    for(int i=1;i<=N;i++)
    {
        COS=SIN=0;
        for(int j=1;j<=N;j++)
        {
            theta = 2*pi*(double)i*(double)j/(double)N;
            COS+=(double)data[i-1]*cos(theta);
            SIN-=(double)data[i-1]*sin(theta);
        }
        temp[i-1]=(int)sqrt(COS*COS+SIN*SIN);
    }
    for(int i=0;i<N;i++){
        data[i]=temp[i];
    }
}

// Reverse Matrix
void switchMatrix(int src[][500],int des[][500],int N,int M)
{
    for(int i=0;i<M;i++)
    for(int j=0;j<N;j++)
        des[i][j]=src[j][i];
}

//Processing PGM file
void ProcessPGM()
{
    cout<<"Processing:";
    
    int temp2[500][500];
    
    for(int j=0;j<height;j++)
    {
        FFT(data[j],width);
    }
    
    switchMatrix(data,temp2,height,width);
    
    for(int j=0;j<width;j++)
    {
        FFT(temp2[j],height);
    }
    
    switchMatrix(temp2,data_out,width,height);
    
    cout<<" Done!"<<endl;
}

//Read PGM file
void ReadPGM(const char* filename)
{
    fstream src;
    src.open(filename,ios::in);

    src>>mark>>height>>width>>gmax;
	cout<<"Type:"<<mark<<endl<<"Size:"<<height<<" "<<width<<endl;

	for(int i=0;i<height;i++)
	for(int j=0;j<width;j++)
	{
		src>>data[i][j];
		//data_out[i][j] = data[i][j];
	}
	src.close();
	cout<<"Read PGM file: Done!"<<endl;
}

// Save PGM file
void SavePGM(const char* filename)
{
    fstream dst;
    dst.open(filename,ios::out);
    dst<<mark<<endl;
	dst<<height<<" "<<width<<endl<<gmax<<endl;

	for(int i=0;i<height;i++)
	{
		dst<<data_out[i][0];
		for(int j=1;j<width;j++)
			dst<<" "<<data_out[i][j];
		dst<<endl;
	}
	dst.close();
    cout<<"Save PGM file: Done!"<<endl;
}
