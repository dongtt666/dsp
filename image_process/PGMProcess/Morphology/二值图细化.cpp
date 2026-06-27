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
    for(int i=0;i<height;i++)
    {
    	for(int j=0;j<width;j++)
    	{
    		data[i][j]=(data[i][j]>120)?255:0;
    	}
    }
}

//Processing PGM file
void ProcessPGM()
{
    //------------------------ 二值图细化-------------------------//
    /*
    |p3|p2|p9|
    |p4|p1|p8|
    |p5|p6|p7|
    */
    /*快速细化算之一：
    1.(1) 2<=N(p1)<=6   N(p)为p邻域非零点个数
      (2) S(p1)=1       S(p)为p2~p9,从0~1变化次数，此条件决定待删区域只有2个连同块
      (3) p2*p4*p6=0 || S(p1)!=1
      (4) p4*p6*p8=0 || S(p1)!=1
    2. 同步骤1，只修改(3)(4)两条件为
          p2*p4*p8=0 || S(p1)!=1
          p2*p6*p8=0 || S(p1)!=1
      循环直至删无可删
    */
    cout<<"Processing:";
    bool condition1,condition2,condition3,condition4;
    int temp,count=1,change=0,number,p[10];
    bool firstStep = true;
    
    while(count>0){
        count = 0;
        
        for(int i=1;i<height-1;i++)
        {
        	for(int j=1;j<width-1;j++)
        	{
        	    change=0,number=0;
        	    p[2] = data[i-1][j-1]; p[1] = data[i-1][j]; p[8] = data[i+1][j+1];
        	    p[3] = data[i][j-1]; p[0] = data[i][j];   p[7] = data[i][j+1];
        	    p[4] = data[i+1][j-1]; p[5] = data[i+1][j];   p[6] = data[i+1][j+1];
        	    
        	    if(p[0]==0) continue;
        	    
        	    if(p[1]>0) number++;
        	    for(int k=2;k<9;k++){
        	        if(p[k]>p[k-1]) change++;
        	        if(p[k]>0) number++;
        	    }
        	    
        	    condition1=(number>=2&&number<=6)?true:false;
        	    condition2=(change==1)?true:false;
        	    
        	    if(firstStep){
        	        condition3=(p[2]*p[4]*p[6]==0)?true:false;
        	        condition4=(p[4]*p[6]*p[8]==0)?true:false;
        	        firstStep = false;
        	    }
        	    else{
        	        condition3=(p[2]*p[4]*p[8]==0)?true:false;
        	        condition4=(p[2]*p[6]*p[8]==0)?true:false;
        	        firstStep = true;
        	    }
        	    
        	    //同时满足上面4条件则删除该点
        		if (condition1&&condition2&&condition3&&condition4){
        		    data[i][j] = 0;
        		    count++;
        		} 
        		
        		data_out[i][j]= data[i][j];
        	}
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
		data_out[i][j] = 0;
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
