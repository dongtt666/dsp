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
	ReadPGM("chess.pgm");
	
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
    //------------------------ 角点检测 -------------------------//
    /*思路：先用十字结构膨胀，再用菱形结构腐蚀，
            最后原始图像与腐蚀后的图像做差得到包含角点的图像
      5*5结构元素：
      |0|0|1|0|0|                |0|0|1|0|0|
      |0|0|1|0|0|                |0|1|1|1|0|
      |1|1|1|1|1|                |1|1|1|1|1|
      |0|0|1|0|0|                |0|1|1|1|0|
      |0|0|1|0|0|                |0|0|1|0|0|
       十字结构                    菱形结构
       注意：以上结构只对直角检测有效，要想有好的效果，需要再另外配合X形结构和矩形结构
       先用X结构膨胀，再用矩形结构腐蚀，
    */
    
    cout<<"Processing:";
    int data_temp[500][500]={0},sum = 0;
    
    //十字结构膨胀
    for(int i=2;i<height-2;i++)
    for(int j=2;j<width-2;j++)
    {
        if(data[i][j]>0){
            data_temp[i][j]=1;
            for(int k=-2;k<3&&k!=0;k++){
                data_temp[i+k][j] = 1;
                data_temp[i][j+k] = 1;
    	   }
        }
    }
    
    //菱形结构腐蚀
    for(int i=2;i<height-2;i++)
    for(int j=2;j<width-2;j++)
    {
        sum = data_temp[i][j];
        for(int k=-2;k<3&&k!=0;k++){
            sum+=data_temp[i+k][j];
            sum+=data_temp[i][j+k];
    	}
    	sum+=data_temp[i-1][j-1]+data_temp[i-1][j+1]+data_temp[i+1][j-1]+data_temp[i+1][j+1];
    	
    	if(sum<13){
            data_out[i][j]=0;
        }else{
            data_out[i][j]=255;
        }
    }
    
    //角点图 = 原始图像 - 腐蚀后的图像
    for(int i=2;i<height-2;i++)
    for(int j=2;j<width-2;j++){
        data_out[i][j]= data[i][j]-data_out[i][j];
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
