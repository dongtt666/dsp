#include<windows.h>
#include<iostream>
using namespace std;

#include <mmsystem.h> //导入声音头文件库
#pragma comment(lib,"winmm.lib")//导入声音的链接库

#include "playTest.hpp"
#include "playTest2.hpp"

int main()
{
	//PlaySound("a.wav", NULL, SND_LOOP|SND_FILENAME|SND_ASYNC);
	//Sleep(5000);
	//Beep(300,1000);
	//Sleep(3000);
	//mciSendString("open a.wav" , NULL, 0, 0);
	//mciSendString("play a.wav" , NULL, 0, 0);
	//Sleep(5000);
	//Sleep(3000);
	//::MessageBeep(MB_OK);
	//Sleep(3000);
	//sndPlaySound("a.wav",SND_ASYNC);
	//Sleep(3000);
	
	//play();
	//play2();
	/*//生日快乐
	unsigned FREQUENCY[] = {392,392,440,392,523,494,
              392,392,440,392,587,523,
              392,392,784,659,523,494,440,
              689,689,523,587,523};

    unsigned DELAY[] = {375,125,500,500,500,1000,
              375,125,500,500,500,1000,
              375,125,500,500,500,500,1000,
              375,125,500,500,500,1000};
    int i;
    for (i = 0; i < 25; i++)
    {
        Beep(FREQUENCY[i], DELAY[i]);
    }
    */
    //改正后的乐谱
    unsigned FREQUENCY[] = {392,392,440,392,523,494,
              392,392,440,392,587,523,
              392,392,784,659,523,494,440,
              689,689,689,523,587,523};

    unsigned DELAY[] = {375,125,500,500,500,1000,
              375,125,500,500,500,1000,
              375,125,500,500,500,500,1000,
              375,125,500,500,500,1000};
    int i;
    for (i = 0; i < 26; i++)
    {
        Beep(FREQUENCY[i], DELAY[i]);
    }

/*
	MessageBeep(MB_OK);
	Sleep(3000);
	MessageBeep(MB_ICONWARNING);
	Sleep(3000);
	MessageBeep(MB_ICONSTOP);
	Sleep(3000);
	MessageBeep(MB_ICONERROR);
	Sleep(3000);
	MessageBeep(MB_ICONEXCLAMATION);
*/
	return 0;
}
