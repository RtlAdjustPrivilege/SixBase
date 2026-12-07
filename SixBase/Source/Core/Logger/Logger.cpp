#include "Logger.h"

namespace SixBase
{
	Logger::Logger()
	{
		if (GetConsoleWindow() == nullptr)
		{
			m_ConsoleExisted = false;
			AllocConsole();
		}

		SetConsoleTitleA("SixBase");

		m_ConsoleOut.open("CONOUT$", std::ios_base::out | std::ios_base::app);
	}

	Logger::~Logger()
	{
		m_ConsoleOut.close();

		if (!m_ConsoleExisted)
			FreeConsole();
	}
}
