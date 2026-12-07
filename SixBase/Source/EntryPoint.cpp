#include "Core/Logger/Logger.h"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
	using namespace SixBase;
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(module);

		g_Module = module;
		g_MainThread = CreateThread(nullptr, 0, [](PVOID) -> DWORD
		{
			auto logger = std::make_unique<Logger>();

			try
			{
				logger->Info("Initializing.");

				while (!(GetAsyncKeyState(VK_END) & 0x8000))
				{
					std::this_thread::sleep_for(10ms);
				}
			}
			catch (std::exception const& e)
			{
				logger->Info("[Error]: {}", e.what());
				MessageBoxA(nullptr, e.what(), "Error", MB_OK | MB_ICONERROR);
			}

			logger->Info("Exiting.");

			logger.reset();

			CloseHandle(g_MainThread);
			FreeLibraryAndExitThread(g_Module, 0);
		}, nullptr, 0, &g_MainThreadId);
	}

	return TRUE;
}
