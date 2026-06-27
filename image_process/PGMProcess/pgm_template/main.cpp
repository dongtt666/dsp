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
	cout<<"Please input the PGM file you want to deal:";
	cin>>filename;
	
	ReadPGM(filename);
	
	ProcessPGM();

    SavePGM("result.pgm");
	return 0;
}

//Processing PGM file
void ProcessPGM()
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
