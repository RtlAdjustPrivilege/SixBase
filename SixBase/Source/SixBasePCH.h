#pragma once

#include <Windows.h>

#include <iostream>
#include <fstream>
#include <format>
#include <string>
#include <string_view>
#include <utility>

#include <thread>
#include <chrono>

#include <cassert>
#include <concepts>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace SixBase
{
	using namespace std::chrono_literals;
	
	inline HMODULE g_Module = nullptr;
	inline DWORD g_MainThreadId = 0;
	inline HANDLE g_MainThread = nullptr;
}