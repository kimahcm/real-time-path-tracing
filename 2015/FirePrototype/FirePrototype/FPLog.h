#ifndef FPLOG_H
#define FPLOG_H

#include <string>
#include <ctime>

namespace fpn {
	class FPLog
	{
	private:

		bool logCreated;

		FILE* file;

		time_t m_time;
		struct tm* m_timeNow;

		std::string m_logPath;
		std::string m_extension;
		std::string m_finalLogPath;

		const char* m_lastImgRight;
		const char* m_lastImgLeft;

		const char* m_errorScenePath;
	public:
		FPLog();
		~FPLog();

		void LogSucess(const char* imgPathRight, const char* imgPathLeft, clock_t timer);
		void LogFailure(const char* errorScenePath, int type);
	};
}
  

#endif