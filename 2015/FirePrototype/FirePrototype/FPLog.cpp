#include "stdafx.h"

#include <stdlib.h>
#include <stdio.h>
#include "FPlog.h"

namespace fpn {

	FPLog::FPLog()
	{
		m_time = time(0);		// Time now
		m_timeNow = localtime(&m_time);

		m_logPath = "..\\..\\data\\log\\maxwellVR_";
		m_extension = ".log";

		m_finalLogPath = m_logPath + std::to_string(m_timeNow->tm_mday) 
						+ "_" + std::to_string(m_timeNow->tm_mon) 
						+ "_" + std::to_string(m_timeNow->tm_year)
						+ "_" + std::to_string(m_timeNow->tm_hour) 
						+ "_" + std::to_string(m_timeNow->tm_min) 
						+ "_" + std::to_string(m_timeNow->tm_sec) + m_extension;
	}

	FPLog::~FPLog()
	{

	}

	void FPLog::LogSucess(const char* imgPathRight, const char* imgPathLeft, clock_t timer)
	{
		m_lastImgRight = imgPathRight;
		m_lastImgLeft = imgPathLeft;

		if (!file) {
			file = fopen(m_finalLogPath.c_str(), "w");
		}
		else
		{
			file = fopen(m_finalLogPath.c_str(), "a");
		}

		time_t getTime = time(0);		
		struct tm* getTimeNow = localtime(&getTime);

		std::string time = std::to_string(getTimeNow->tm_hour) + ":" + std::to_string(getTimeNow->tm_min) + ":" + std::to_string(getTimeNow->tm_sec);

		char timerrr[50];
		sprintf(timerrr, "%d", timer);
		fputs("---- SUCCESS ----", file); fputs("\n", file);			
		fputs("Rendered image for right eye: ", file); fputs(m_lastImgRight, file); fputs("\n", file);
		fputs("Rendered image for left eye: ", file); fputs(m_lastImgLeft, file); fputs("\n", file);
		fputs("Logged at: ", file); fputs(time.c_str(), file); fputs("\n", file);
		fputs("Time to update Oculus: ", file); fputs(timerrr, file);
		fclose(file);

		//delete getTimeNow;

		if (file)
			fclose(file);
	}

	void FPLog::LogFailure(const char* errorScenePath, int type)
	{
		m_errorScenePath = errorScenePath;

		if (!file) {
			file = fopen(m_finalLogPath.c_str(), "w");
		}
		else
		{
			file = fopen(m_finalLogPath.c_str(), "a");
		}

		time_t getTime = time(0);
		struct tm* getTimeNow = localtime(&getTime);

		std::string time = std::to_string(getTimeNow->tm_hour) + ":" + std::to_string(getTimeNow->tm_min) + ":" + std::to_string(getTimeNow->tm_sec);

		fputs("---- FAILURE ----", file); fputs("\n", file);
		fputs("Last successful rendered image for right eye: ", file); fputs(m_lastImgRight, file); fputs("\n", file);
		fputs("Last successful rendered image for left eye: ", file); fputs(m_lastImgLeft, file); fputs("\n", file);
		fputs("Error MXS file can be found at: ", file); fputs(m_errorScenePath, file); fputs("\n", file);
		if (type == 0)
		{
			// Right camera failed
			fputs("Right camera failed.", file); fputs("\n", file);
		}
		else if (type == 1)
		{
			// Left camera failed
			fputs("Left camera failed.", file); fputs("\n", file);
		}
		else if (type == 2)
		{
			// Both failed
			fputs("Both cameras failed.", file); fputs("\n", file);
		}
		else
		{
			fputs("Unrecognized camera failed.", file); fputs("\n", file);
		}

		fputs("Logged at: ", file); fputs(time.c_str(), file); fputs("\n", file);
		fclose(file);

		//delete getTimeNow;

		if (file)
			fclose(file);
	}
}




