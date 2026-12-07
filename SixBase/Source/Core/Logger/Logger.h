#pragma once

#include "Core\Module\ModuleManager.h"
#include "Core\Module\Module.h"

namespace SixBase
{
	class Logger final : public Module
	{
	public:
		Logger() = default;
		~Logger() override = default;

		Logger(const Logger&) = delete;
		Logger(Logger&&) = delete;
		Logger& operator=(const Logger&) = delete;
		Logger& operator=(Logger&&) = delete;
		
		bool Initialize() override;
		void Shutdown() override;

		static Logger& Get()
		{
			return ModuleManager::Get<Logger>();
		}

		template <typename... Args>
		void Info(std::format_string<Args...> format, Args&&... args)
		{
			Log(Level::Info, std::format(format, std::forward<Args>(args)...));
		}

		template <typename... Args>
		void Warning(std::format_string<Args...> format, Args&&... args)
		{
			Log(Level::Warning, std::format(format, std::forward<Args>(args)...));
		}

		template <typename... Args>
		void Error(std::format_string<Args...> format, Args&&... args)
		{
			Log(Level::Error, std::format(format, std::forward<Args>(args)...));
		}

		template <typename... Args>
		void Debug(std::format_string<Args...> format, Args&&... args)
		{
#ifdef SIXBASE_DEBUG
			Log(Level::Debug, std::format(format, std::forward<Args>(args)...));
#else
			(void)format;
			((void)args, ...);
#endif
		}

	private:
		enum class Level
		{
			Debug,
			Info,
			Warning,
			Error
		};

		void Log(Level level, std::string_view message);
		static std::string GetTimestamp();

		std::ofstream m_ConsoleOut;
		bool m_ConsoleExisted = true;
	};
}