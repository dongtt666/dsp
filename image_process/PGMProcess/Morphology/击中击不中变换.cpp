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
void ProcessPGM();
//Get Binary image
void Gray2Binary();

int main (int argc, char *argv[])
{
	char* filename = new char;
//	cout<<"Please input the PGM file you want to deal:";
//	cin>>filename;
//
//	ReadPGM(filename);
	ReadPGM("lena.pgm");
	
	Gray2Binary();
	
	ProcessPGM();

    SavePGM("result.pgm");
	return 0;
}

//Get Binary image
void Gray2Binary(){
    for(int i=0;i<height-1;i++)
    {
    	for(int j=0;j<width-1;j++)
    	{
    		data[i][j]=(data[i][j]>120)?255:0;
    	}
    }
}

//Processing PGM file
void ProcessPGM()
{
    cout<<"Processing:";
    int temp;
    int data_temp[500][500];

    for(int i=1;i<height;i++)
    {
    	for(int j=1;j<width;j++)
    	{

    	    //------------------------ 击中击不中变换 -------------------------//
            //用腐蚀来实现
            /*例如模板如下
            |0|+|0|     |0|+|0|     |0|-|0|
            |-|+|0|     |0|+|0|     |+|-|0|
            |0|+|-|     |0|-|0|     |0|0|+|
            */
    		temp = data[i-1][j]+data[i-1][j-1]+data[i+1][j+1];
    		if (temp<255*3) data_temp[i][j] = 0;
    		else data_temp[i][j] = 255;
    		
    		/* 端点检测结构元素
    		|-|-|-|     |-|-|0|     |0|0|0|     |0|-|-|
            |-|+|-|     |-|+|0|     |-|+|-|     |0|+|-|
            |0|0|0|     |-|-|0|     |-|-|-|     |0|-|-|
            上端点      左端点      下端点      右端点
            */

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
