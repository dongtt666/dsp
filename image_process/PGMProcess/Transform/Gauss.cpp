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

int main (int argc, char *argv[])
{
	char* filename = new char;
//	cout<<"Please input the PGM file you want to deal:";
//	cin>>filename;
//
//	ReadPGM(filename);
	ReadPGM("lena.pgm");
	ProcessPGM();

    SavePGM("result.pgm");
	return 0;
}

//Processing PGM file
void ProcessPGM()
{
    cout<<"Processing:";
    int temp;

    for(int i=1;i<height-1;i++)
    {
    	for(int j=1;j<width-1;j++)
    	{
    		//Px = data[i-1][j+1]+2*data[i][j+1]+data[i+1][j+1]-data[i-1][j-1]-2*data[i][j-1]-data[i+1][j-1];
    		//Py = data[i-1][j-1]+2*data[i-1][j]+data[i-1][j+1]-data[i+1][j-1]-2*data[i+1][j]-data[i+1][j-1];
    		temp = int((float)(data[i-1][j-1]+data[i-1][j+1]+data[i+1][j-1]+data[i+1][j-1]
                   +4*data[i][j]+2*(data[i-1][j]+data[i+1][j]+data[i][j-1]+data[i][j+1]))/16);
    		if (temp<0) temp = 1;
    		else if (temp>255) temp = 255;

    		data_out[i][j] = temp;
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
