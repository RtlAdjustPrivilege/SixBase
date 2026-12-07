#pragma once

#include <Windows.h>

#include <iostream>
#include <fstream>

#include <thread>
#include <chrono>

#include <memory>

namespace SixBase
{
	using namespace std::chrono_literals;
	
	inline HMODULE g_Module = nullptr;
	inline DWORD g_MainThreadId = 0;
	inline HANDLE g_MainThread = nullptr;
}