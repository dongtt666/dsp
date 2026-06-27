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

const float pi = 3.141593;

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
	dst<<height<<" "<<width<<endl<<gmax<<endl;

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
	
	//Sobel Ëã×Ó
	int Px,Py,temp;
	int center_x = width/2;
	int center_y = height/2;
	float q = pi/6;

  for(int i=0;i<height;i++)
  {
		for(int j=0;j<width;j++)
		{
			
			//temp = data[i][width-1-j];
			//temp = data[height-1-i][j];
			//temp = data[j][i];
			//temp = data[height-1-i][width-1-j];  //four directions
		//	temp = data[height-1-i][j];   //top&down
			//temp = data[i][width-1-j];    //left&right
		//	data_out[i][j] = temp;
			//temp = data[i][j];
//			his[temp]++;

            //rotate 30 deg ¼ÙÈçÐý×ªq deg
            
            Px = center_x+(int)((float)(i-center_x)*cos(q)+(float)(j-center_y)*sin(q));
            Py = center_y+(int)((float)(j-center_y)*cos(q)-(float)(i-center_x)*sin(q));
            data_out[Px][Py] = data[i][j];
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
