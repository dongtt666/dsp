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

void DFT(float data[],int N);

int main (int argc, char *argv[])
{
	int N = 10;
	float data[500],max=0;
	for(int i=1;i<=N;i++){
		data[i-1]=sin((float)i/10.0);
	}
	
	DFT(data,N);
	cout<<"DFT result for "<<N<<" points is :"<<endl;
	for(int i=1;i<=N;i++){
		if(data[i]>max){
			max=data[i];
		}
		cout<<data[i-1]<<endl;
	}
	
	cout<<"Max value : "<<max<<endl;
	
	return 0;
}

//FFT
void DFT(float data[],int N)
{
    float temp[500],COS=0,SIN=0,theta=0;
    
    for(int i=1;i<=N;i++)
    {
        COS=SIN=0;
        for(int j=1;j<=N;j++)
        {
            theta = 2*pi*(float)i*(float)j/(float)N;
            COS+=(float)data[j-1]*cos(theta);
            SIN-=(float)data[j-1]*sin(theta);
        }
        temp[i-1]=(float)sqrt(COS*COS+SIN*SIN);
    }
    for(int i=0;i<N;i++){
        data[i]=temp[i];
    }
}

