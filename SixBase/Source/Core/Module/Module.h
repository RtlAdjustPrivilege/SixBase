#pragma once

namespace SixBase
{
	class Module
	{
	public:
		virtual ~Module() = default;
		
		Module(const Module&) = delete;
		Module& operator=(const Module&) = delete;
		Module(Module&&) = delete;
		Module& operator=(Module&&) = delete;
		
		virtual bool Initialize() = 0;
		virtual void Shutdown() = 0;
		
	protected:
		Module() = default;
	};
}