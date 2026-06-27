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

float data[500],data_out[500];

// Read WAV file
void ReadWAV(const char* filename);
// Save WAV file
void SaveWAV(const char* filename);
// Processing WAV file
void ProcessWAV();
// FFT
void FFT(float data[],float N);


int main (int argc, char *argv[])
{
	char* filename = new char;
	cout<<"Please input the PGM file you want to deal:";
	cin>>filename;
	
	ReadWAV(filename);
	
	ProcessWAV();

    SaveWAV("result.wav");
	return 0;
}

//FFT
void FFT(float data[],int N)
{
    float temp[500];
    float COS=0,SIN=0,theta=0;
    for(int i=1;i<=N;i++)
    {
        COS=SIN=0;
        for(int j=1;j<=N;j++)
        {
            theta = 2*pi*(float)i*(float)j/(float)N;
            COS+=data[i-1]*cos(theta);
            SIN-=data[i-1]*sin(theta);
        }
        temp[i-1]=sqrt(COS*COS+SIN*SIN);
    }
    for(int i=0;i<N;i++){
        data[i]=temp[i];
    }
}


//Processing WAV file
void ProcessWAV()
{
    cout<<"Processing:";
    
    cout<<" Done!"<<endl;
}

//Read WAV file
void ReadWAV(const char* filename)
{
    fstream src;
    src.open(filename,ios::in);
    
	src.close();
	cout<<"Read WAV file: Done!"<<endl;
}

// Save WAV file
void SaveWAV(const char* filename)
{
    fstream dst;
    dst.open(filename,ios::out);
    
	dst.close();
    cout<<"Save WAV file: Done!"<<endl;
}
