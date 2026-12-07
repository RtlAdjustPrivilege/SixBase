#include "Logger.h"

namespace SixBase
{
	namespace
	{
		constexpr std::string_view RESET = "\033[0m";
		constexpr std::string_view GRAY = "\033[90m";
		constexpr std::string_view CYAN = "\033[36m";
		constexpr std::string_view YELLOW = "\033[33m";
		constexpr std::string_view RED_BOLD = "\033[1;31m";
	}

	bool Logger::Initialize()
	{
		if (GetConsoleWindow() == nullptr)
		{
			if (!AllocConsole())
			{
				return false;
			}
		}
		else
		{
			m_ConsoleExisted = true;
		}

		if (const HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE); consoleHandle != INVALID_HANDLE_VALUE)
		{
			if (DWORD mode = 0; GetConsoleMode(consoleHandle, &mode))
			{
				SetConsoleMode(consoleHandle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
			}
		}


		m_ConsoleOut.open("CONOUT$", std::ios::out | std::ios::app);

		if (!m_ConsoleOut.is_open())
		{
			return false;
		}

		Info("Logger initialized.");
		return true;
	}

	void Logger::Shutdown()
	{
		if (m_ConsoleOut.is_open())
		{
			Info("Logger shutting down.");
			m_ConsoleOut.flush();
			m_ConsoleOut.close();
		}

		if (!m_ConsoleExisted)
		{
			FreeConsole();
		}
	}

	void Logger::Log(const Level level, const std::string_view message)
	{
		if (!m_ConsoleOut.is_open())
		{
			return;
		}

		std::string_view color;
		std::string_view tag;

		switch (level)
		{
		case Level::Debug:
			color = GRAY;
			tag = "DEBUG";
			break;
		case Level::Info:
			color = CYAN;
			tag = "INFO ";
			break;
		case Level::Warning:
			color = YELLOW;
			tag = "WARN ";
			break;
		case Level::Error:
			color = RED_BOLD;
			tag = "ERROR";
			break;
		}

		const std::string timestamp = GetTimestamp();

		m_ConsoleOut << GRAY << '[' << timestamp << "] "
			<< color << "[SixBase] [" << tag << "]: "
			<< message << RESET << '\n';

		m_ConsoleOut.flush();
	}

	std::string Logger::GetTimestamp()
	{
		const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
		const std::chrono::zoned_time localTime{std::chrono::current_zone(), now};
		return std::format("{:%H:%M:%S}", localTime);
	}
}
