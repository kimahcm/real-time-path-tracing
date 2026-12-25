#include "stdafx.h"
#include "FPMaxwellSource.h"

// --------------------------------------------------------------------- Definitions for MaxwellSource.h

char* monate[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec", NULL };

void  daGetTimeAndDate(char* time, char* date)
{
	struct tm*      pTimeStruct;
	time_t          timeFrom1970;
	int             year;

	timeFrom1970 = ::time(NULL);
	pTimeStruct = localtime(&timeFrom1970);

	sprintf(time, "%02d:%02d:%02d", pTimeStruct->tm_hour, pTimeStruct->tm_min, pTimeStruct->tm_sec);
	year = 1900 + pTimeStruct->tm_year;
	sprintf(date, "%02d-%s-%04d", pTimeStruct->tm_mday, monate[pTimeStruct->tm_mon], year);
}

byte callBack(byte isError, const char *pMethod, const char *pError, const void *pValue)
{
	if (isError)
	{
		printf("Error in Method  = %s \n error = %s  \n value = %d\n", pMethod, pError, pValue);
	}
	return (0);
}