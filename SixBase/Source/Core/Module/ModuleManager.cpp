#include "ModuleManager.h"

namespace SixBase
{
	ModuleManager::~ModuleManager()
	{
		ShutdownAllImpl();
	}

	ModuleManager& ModuleManager::GetInstance()
	{
		static ModuleManager instance;
		return instance;
	}

	bool ModuleManager::InitializeAll()
	{
		return GetInstance().InitializeAllImpl();
	}

	void ModuleManager::ShutdownAll() noexcept
	{
		GetInstance().ShutdownAllImpl();
	}

	bool ModuleManager::InitializeAllImpl()
	{
		m_InitializedModules.reserve(m_PendingModules.size());
		m_ModuleLookup.reserve(m_PendingModules.size());

		for (auto& [typeId, module] : m_PendingModules)
		{
			try
			{
				if (!module->Initialize())
				{
					ClearPending();
					ShutdownAllImpl();
					return false;
				}
				m_ModuleLookup.emplace(typeId, module);
				m_InitializedModules.push_back(std::move(module));
			}
			catch (...)
			{
				ClearPending();
				ShutdownAllImpl();
				throw;
			}
		}

		ClearPending();
		return true;
	}

	void ModuleManager::ShutdownAllImpl() noexcept
	{
		m_ModuleLookup.clear();

		while (!m_InitializedModules.empty())
		{
			m_InitializedModules.back()->Shutdown();
			m_InitializedModules.pop_back();
		}
		m_InitializedModules.shrink_to_fit();
	}

	void ModuleManager::ClearPending() noexcept
	{
		m_PendingModules.clear();
		m_PendingModules.shrink_to_fit();
	}
}
