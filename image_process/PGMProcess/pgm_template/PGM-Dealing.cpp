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

//Read PGM file
void ReadPGM(const char* filename);
// Save PGM file
void SavePGM(const char* filename);
//Processing PGM file
void Histogram();
//对称等变换
void Mirroring();
//错切变换  -- 此处需要修改写入的width或length属性，即修改SavePGM函数
void stretch();

int main (int argc, char *argv[])
{
	char* filename = new char;
	cout<<"Please input the PGM file you want to deal:";
	cin>>filename;
	
	ReadPGM(filename);
	
	//Histogram();
	Mirroring();

    SavePGM("result.pgm");
	return 0;
}

void stretch()
{
    int temp,k,t;
    float delta=1/3;

    for(int i=1;i<height-1;i++)
    {
    	for(int j=1;j<width-1;j++)
    	{
    		temp = data[i][j];
    		k=j;
    		t=i+(int)(float)k/3.0;
    		data_out[t][j] = temp;
    	}
    }
}

void Mirroring()
{
    int temp;
    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    		//temp = data[height-1-i][width-1-j];  //four directions
    		temp = data[height-1-i][j];   //top&down
    		//temp = data[i][width-1-j];    //left&right
    		data_out[i][j] = temp;
    	}
    }
}

//Processing PGM file
void Histogram()
{
    cout<<"Processing:";
    int level[256]={0},temp,kkk=0;
    float size=(float)(height*width);
    float sum[256]={0},n[256],min=size,max=0;
    
    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    	    temp = data[i][j];
    		level[temp]++;
    	}
    }
    
    for(int i=0;i<256;i++) sum[i] = (float)level[i]/size;
    for(int i=0;i<256;i++)
    {
        n[i]=0;
        for(int j=0;j<=i;j++)
            n[i]+=sum[j];

        if(min>n[i]) min = n[i];
        if(max<n[i]) max = n[i];
    }
    for(int i=0;i<256;i++) n[i]=min+n[i]/(max-min);
    
    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    	    temp = data[i][j];
    		data_out[i][j]=int(n[temp]*255.0);
    	}
    }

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
