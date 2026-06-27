// waveSample.cpp : Defines the entry point for the console application.
//
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")

static const int HDRCOUNT = 10;

int main(int argc, char* argv[])
{
	// Wave格式，只描述一般通用的格式信息
	WAVEFORMATEX waveformat ={WAVE_FORMAT_PCM,// wFormatTag，格式标志
		2,			// nChannels，通道数，单声道数据用单通道，立体声通道用双通道
		44100,		// nSamplesPerSec，采样率（HZ），每秒钟采取样本的次数
		176400,		// nAvgBytesPerSec，每秒转换数据的字节数，for WAVE_FORMAT_PCM，nAvgBytesPerSec = nSamplesPerSec * nBlockAlign
		4,			// nBlockAlign，每个样本的字节数，for WAVE_FORMAT_PCM，nBlockAlign = (nChannels × wBitsPerSample) / 8
		16,			// wBitsPerSample，每个样本的位数，for WAVE_FORMAT_PCM，wBitsPerSample必须等于8或者16
		0			// cbSize，附加在该结构体后面的格式信息的大小
	};


	do
	{
		// 获取一个音频输入设备的句柄
		HWAVEIN hWaveIn;
		// 这个函数很重要，请查看MSDN说明
		MMRESULT liRet = waveInOpen(&hWaveIn,WAVE_MAPPER, &waveformat, (DWORD)NULL,0L,CALLBACK_NULL);
		if (liRet != MMSYSERR_NOERROR)
		{
			printf("Open a audio input drive failed.\n");
			break;
		}

		int i;
		WAVEHDR *pWaveHdr[HDRCOUNT];		// 这种结构体用来定义用于标识音频缓冲的头信息
		// 这里将缓冲和头信息放在连续的内存段
		for (i = 0; i < HDRCOUNT; i++)
		{
			pWaveHdr[i]= (WAVEHDR*)malloc( 24*1024 + sizeof(WAVEHDR) );			// 连续内存块，包括了开辟的缓存
			if (pWaveHdr[i] == NULL){
				return -1;
			}
			ZeroMemory( pWaveHdr[i], sizeof(WAVEHDR) );
			pWaveHdr[i]->dwBufferLength = 24*1024;			// 缓冲字节数
			pWaveHdr[i]->lpData = (LPSTR)(pWaveHdr[i] + 1);	// 指向缓冲
			liRet=waveInPrepareHeader(hWaveIn, pWaveHdr[i], sizeof(WAVEHDR));
			if (liRet != MMSYSERR_NOERROR){
				printf("Exit7\n");
				return -1;
			}
			liRet=waveInAddBuffer(hWaveIn, pWaveHdr[i], sizeof(WAVEHDR));
			if (liRet != MMSYSERR_NOERROR){
				printf("Exit6\n");
				return -1;
			}
		}

		liRet=waveInStart(hWaveIn);
		if (liRet != MMSYSERR_NOERROR){
			printf("Exit5\n");
			return -1;
		}

		int nhdr = 0;
		FILE *fp = NULL;
		//errno_t liError = fopen_s(&fp, "hello.wav", "wb");
		fp=fopen("hello.wav", "wb");
		if(NULL == fp)
		{
			printf("Open file failed.\n");
			return -1;
		}
		fwrite("RIFF", 1, 4, fp);

		unsigned int dwDataLength = 1024*1024;
		unsigned int waveformatSize = sizeof(WAVEFORMATEX);
		unsigned int Sec=(1024*1024 + waveformatSize);
		fwrite(&Sec,sizeof(Sec), 1, fp);
		fwrite("WAVE",4, 1, fp);
		fwrite("fmt ", 1, 4, fp);
		fwrite(&waveformatSize, sizeof(waveformatSize), 1, fp);
		fwrite(&waveformat.wFormatTag,sizeof(waveformat.wFormatTag), 1, fp);
		fwrite(&waveformat.nChannels,sizeof(waveformat.nChannels), 1, fp);
		fwrite(&waveformat.nSamplesPerSec,sizeof(waveformat.nSamplesPerSec), 1, fp);
		fwrite(&waveformat.nAvgBytesPerSec,sizeof(waveformat.nAvgBytesPerSec), 1, fp);
		fwrite(&waveformat.nBlockAlign,sizeof(waveformat.nBlockAlign), 1, fp);
		fwrite(&waveformat.wBitsPerSample,sizeof(waveformat.wBitsPerSample), 1, fp);
		fwrite(&waveformat.cbSize,sizeof(waveformat.cbSize), 1, fp);
		fwrite("data",4, 1, fp);
		fwrite(&dwDataLength,sizeof(dwDataLength), 1, fp);

		for(;;){
			printf("goto sleep\n");
			Sleep(500);
			while (pWaveHdr[nhdr]->dwFlags & WHDR_DONE){
				printf("do some output: %d!\n", nhdr);
				int offset, writed=0;
				int length = pWaveHdr[nhdr]->dwBytesRecorded;
				for (offset = 0; writed >= 0 && offset < length; offset += writed){
					writed = fwrite(pWaveHdr[nhdr]->lpData+offset, 1, length-offset, fp);
					printf("write: %d\n", writed);
				}
				liRet = waveInAddBuffer(hWaveIn, pWaveHdr[nhdr], sizeof(WAVEHDR));
				if (liRet != MMSYSERR_NOERROR){
					printf("Exit4dd\n");
					return -1;
				}
				nhdr = (nhdr+1)%HDRCOUNT;
			}
		}
		fclose(fp);

		liRet=waveInStop(hWaveIn);
		if (liRet != MMSYSERR_NOERROR){
			printf("Exit3\n");
			return -1;
		}

		liRet=waveInReset(hWaveIn);
		if (liRet != MMSYSERR_NOERROR){
			printf("Exit2\n");
			return -1;
		}

		for (i = 0; i < HDRCOUNT; i++){
			liRet=waveInUnprepareHeader(hWaveIn, pWaveHdr[i], sizeof(WAVEHDR));
			if (liRet != MMSYSERR_NOERROR){
				printf("Exit1\n");
				return -1;
			}
			free(pWaveHdr[i]);
		}

		liRet=waveInClose(hWaveIn);
		if (liRet != MMSYSERR_NOERROR){
			printf("Exit0\n");
			return -1;
		}


	} while (false);


	return 0;
}
