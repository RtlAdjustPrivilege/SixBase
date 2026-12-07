#include <Core\Logger\Logger.h>

DWORD WINAPI MainThread(LPVOID lpParam)
{
	using namespace SixBase;
	
	ModuleManager::RegisterModule<Logger>();
			
	try
	{
		if (!ModuleManager::InitializeAll()) {
			CloseHandle(g_MainThread);
			FreeLibraryAndExitThread(g_Module, 0);
		}
		
		Logger::Get().Info("Initializing...");
				
		Logger::Get().Warning("Frame time exceeded {}ms", 16.67f);
		Logger::Get().Debug("Loaded config value: {}", 42);

		while (!(GetAsyncKeyState(VK_END) & 0x8000))
		{
			std::this_thread::sleep_for(10ms);
		}
	}
	catch (std::exception const &e)
	{
		Logger::Get().Error("[Error]: {}", e.what());
		MessageBoxA(nullptr, e.what(), "Error", MB_OK | MB_ICONERROR);
	}
			
	Logger::Get().Info("Exiting.");
			
	ModuleManager::ShutdownAll();
			
	CloseHandle(g_MainThread);
	FreeLibraryAndExitThread(g_Module, 0);
}

BOOL APIENTRY DllMain(const HMODULE module, const DWORD reason, LPVOID)
{
	using namespace SixBase;
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(module);

		g_Module = module;
		g_MainThread = CreateThread(nullptr, 0, &MainThread, nullptr, 0, &g_MainThreadId);
	}
	
	return TRUE;
}
