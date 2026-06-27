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

/*************************************************************************
#define WIDTH  512
#define HEIGHT 512

struct PGM
{
	char* mark;
	int height;
	int width;
	int max_gray;
	
	int data[WIDTH][HEIGHT];
};

//definations of functions
PGM ReadPGM(char* name);
void SavePGM(char* name,PGM img);

/***************************************************************************/

int main (int argc, char *argv[])
{
	int height,width,gmax;
	int data[500][500],data_out[500][500];
	int his[256]={0};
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
	dst<<height<<" "<<height+(int)((float)width/3.0)<<endl<<gmax<<endl;

//Read PGM
	for(int i=0;i<height;i++)
		for(int j=0;j<width;j++)
		{
			src>>data[i][j];
			//data_out[i][j] = data[i][j];
		}
			

//Processing PGM file
/************************ processing *****************************/
	// Used for transform to picture
	//int count,Tm[3][3];
	
	//Sobel Ыузг
	int Px,Py,temp,t,k;
    float delta=1/3;

    for(int i=1;i<height-1;i++)
    {
    	for(int j=1;j<width-1;j++)
    	{
    		//temp = data[i][width-1-j];
    		//temp = data[height-1-i][j];
    		//temp = data[j][i];
    		temp = data[i][j];
    		k=j;
    		t=i+(int)(float)k/3.0;
    		data_out[t][j] = temp;
    		//temp = data[i][j];
    //			his[temp]++;
    	}
    }
  

/********************* process finished **************************/

// Save PGM
	for(int i=0;i<height+(int)((float)width/3.0);i++)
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

/*
// implements of functions
PGM ReadPGM(char* name)
{
	fstream in(name,ios::in);
	PGM img;
	in>>img.mark>>img.height>>img.width>>img.max_gray;
	for(int i=0;i<img.height;i++)
		for(int j=0;j<img.width;j++)
			in>>img.data[i][j];

	return img;
}

void SavePGM(char* name,PGM img)
{
	fstream out(name,ios::out);
	//put PGM header
	out<<img.mark<<endl<<img.height<<" "<<img.width<<endl<<img.max_gray<<endl;

	//put PGM data
	for(int i=0;i<img.height;i++)
		for(int j=0;j<img.width;j++)
			out<<img.data[i][j];
}
*/
