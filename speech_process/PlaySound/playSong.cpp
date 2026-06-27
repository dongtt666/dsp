#include<windows.h>
#include<iostream>
using namespace std;


#define ONE_BEEP    600
#define HALF_BEEP    300

#define NOTE_1      440
#define NOTE_2      495
#define NOTE_3      550
#define NOTE_4      587
#define NOTE_5      660
#define NOTE_6      733
#define NOTE_7      825
#define NOTE_NONE    Sleep(ONE_BEEP);

#define A 264
#define B 297
#define C 330
#define D 352
#define E 396
#define F 440
#define G 495
#define H 528
#define T 600

/*
1 1 5 5 | 6 6 5- | 4 4 3 3 | 2 2 1- |
5 5 4 4 | 3 3 2- | 5 5 4 4 | 3 3 2- |
1 1 5 5 | 6 6 5- | 4 4 3 3 | 2 2 1- :||
*/

int main()
{
	unsigned FREQUENCY[] = {
		A,A,E,E, F,F,E,E, D,D,C,C, B,B,A,A,
		E,E,D,D, C,C,B,B, E,E,D,D, C,C,B,A,
		A,A,E,E, F,F,E,E, D,D,C,C, B,B,A,A,A
	};

    unsigned DELAY[] = {
    	T,T,T,T, T,T,T,T, T,T,T,T, T,T,T,T,
    	T,T,T,T, T,T,T,T, T,T,T,T, T,T,T,T,
    	T,T,T,T, T,T,T,T, T,T,T,T, T,T,T,T,T
	};
	
	for (int i = 0; i < 49; i++)
    {
        Beep(FREQUENCY[i], DELAY[i]);
    }
    
	return 0;
}
