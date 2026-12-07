#pragma once

namespace SixBase
{
	class Logger
	{
	public:
		explicit Logger();
		~Logger();
		
		Logger(Logger const&) = delete;
		Logger(Logger&&) = delete;
		Logger& operator=(Logger const&) = delete;
		Logger& operator=(Logger&&) = delete;

		template <typename... Args>
		void Info(std::format_string<Args...> format, Args&&... args)
		{
			const std::string formatted = std::format(format, std::forward<Args>(args)...);
			m_ConsoleOut << "[SixBase]: " << formatted << '\n';
			m_ConsoleOut.flush();
		}
		
	private:
		std::ofstream m_ConsoleOut;
		
		bool m_ConsoleExisted = true;
	};
}