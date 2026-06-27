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
int height=0,width=0,gmax;
int data[500][500],data_out[500][500];
int level[256];
float sum[256],n[256];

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
    float min=(float)(height*width),max=0;

    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    	    temp = data[i][j];
    		level[temp]++;
    		sum[temp] = (float)level[temp]/(float)(height*width);
    	}
    }
    
    for(int i=0;i<256;i++)
    {
        n[i]=0;
        for(int j=0;j<=i;j++)
            n[i]+=sum[j];
            
        if(min>n[i]) min = n[i];
        if(max<n[i]) max = n[i];
    }
    
    for(int i=0;i<256;i++)
    {
        n[i]=min+n[i]/(max-min);
    }
    
    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    	    temp = data[i][j];
    		data_out[i][j]=int(n[temp]*255.0);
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

