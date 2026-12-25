#ifndef MAXWELLSOURCE_H
#define MAXWELLSOURCE_H

#ifdef _WINDOWS
#include <stdio.h>
#endif

#include <string.h>
#include <math.h>
#include <conio.h>
#define getche() _getche()
#include <time.h>
#include <float.h>
#include <iostream>

#include <maxwellrender.h>
#include <maxwellenums.h>

using namespace std;

char* monate[]; 

void  daGetTimeAndDate(char* time, char* date);
byte callBack(byte isError, const char *pMethod, const char *pError, const void *pValue);

class MyMaxwell : public CmaxwellRender
{
public:
	MyMaxwell()
		: CmaxwellRender(callBack)
	{

	}

	~MyMaxwell()
	{

	}

	virtual bool MyMaxwell::renderState(CmaxwellRender::Cmessage message)
	{
		dword msgID = message.id;
		char time[9]; memset(time, 0, 9);
		char date[12]; memset(date, 0, 12);
		daGetTimeAndDate(time, date);
		switch (message.id)
		{
		case MyMaxwell::Cmessage::START_PROCESS:
		{
			printf("\n [%s %s] Start Process", date, time);
		}
		break;
		case MyMaxwell::Cmessage::START_RENDER:
		{
			printf("\n [%s %s] Start Render", date, time);
		}
		break;
		case MyMaxwell::Cmessage::START_VOXELIZATION:
		{
			printf("\n [%s %s] Start Voxelization\n", date, time);
		}
		break;
		case MyMaxwell::Cmessage::VOXELIZATION_DONE:
		{
			printf("\n [%s %s] Voxelization Done", date, time);
		}
		break;
		case MyMaxwell::Cmessage::RENDER_FRAME:
		{
			dword secs = message.pFrame->secondsPassed % 60;
			dword mins = (message.pFrame->secondsPassed / 60) % 60;
			dword hrs = (message.pFrame->secondsPassed / 3600);
			
			printf("\n [%s %s] Render frame Elapsed time : %dh %dmin %dsec : SL : %f  Benchmark : %f", date, time, hrs, mins, secs, message.pFrame->samplingLevel, message.pFrame->benchmark);
		}
		break;
		case MyMaxwell::Cmessage::RENDER_DONE:
		{
			printf("\n [%s %s] Render done", date, time);
		}
		break;
		case MyMaxwell::Cmessage::END_PROCESS:
		{
			printf("\n [%s %s] End process", date, time);
		}
		break;
		case MyMaxwell::Cmessage::RENDER_ERROR:
		{
			if (message.pText->pString != NULL)
			{
				printf("\n [%s %s] Render Error : %s", date, time, message.pText->pString);
			}
			else
			{
				printf("\n [%s %s] Render Error : No text", date, time);
			}
		}
		break;
		case MyMaxwell::Cmessage::RENDER_WARNING:
		{
			if (message.pText->pString != NULL)
			{
				printf("\n [%s %s] Render Warning : %s", date, time, message.pText->pString);
			}
			else
			{
				printf("\n [%s %s] Render Warning : No text", date, time);
			}
		}
		break;
		case MyMaxwell::Cmessage::PROGRESS:
		{
			dword progress = message.pProgress->progress;
			printf("\r [%s %s] Voxelization Progress : %d", date, time, progress);
		}
		break;
		case MyMaxwell::Cmessage::START_WRITING_IMAGE:
		{
		}
		break;
		case MyMaxwell::Cmessage::END_WRITING_IMAGE:
		{
		}
		break;

		}
		return true;
	};

public:
};

#endif
