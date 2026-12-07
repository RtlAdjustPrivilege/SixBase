#pragma once

#include "Module.h"

namespace SixBase
{
	class ModuleManager
	{
	public:
		ModuleManager(const ModuleManager&) = delete;
		ModuleManager& operator=(const ModuleManager&) = delete;
		ModuleManager(ModuleManager&&) = delete;
		ModuleManager& operator=(ModuleManager&&) = delete;

		template <std::derived_from<Module> M, typename... Args>
		static void RegisterModule(Args&&... args)
		{
			GetInstance().RegisterModuleImpl<M>(std::forward<Args>(args)...);
		}

		static bool InitializeAll();
		static void ShutdownAll() noexcept;

		template <std::derived_from<Module> M>
		static M& Get()
		{
			return GetInstance().GetImpl<M>();
		}

		template <std::derived_from<Module> M>
		static bool Has() noexcept
		{
			return GetInstance().HasImpl<M>();
		}

	private:
		struct PendingEntry
		{
			std::type_index typeId;
			std::shared_ptr<Module> instance;
		};

		ModuleManager() = default;
		~ModuleManager();

		static ModuleManager& GetInstance();

		template <std::derived_from<Module> M, typename... Args>
		void RegisterModuleImpl(Args&&... args)
		{
			const std::type_index typeId(typeid(M));

			for (const auto& [entryTypeId, _] : m_PendingModules)
			{
				assert(entryTypeId != typeId && "Module type is already queued.");
			}
			assert(!m_ModuleLookup.contains(typeId) && "Module type is already initialized.");

			m_PendingModules.push_back(PendingEntry{
				.typeId = typeId,
				.instance = std::make_shared<M>(std::forward<Args>(args)...)
			});
		}

		bool InitializeAllImpl();
		void ShutdownAllImpl() noexcept;

		template <std::derived_from<Module> M>
		M& GetImpl() const
		{
			const auto it = m_ModuleLookup.find(std::type_index(typeid(M)));
			assert(it != m_ModuleLookup.end() && "Module not registered or not yet initialized.");
			return *static_cast<M*>(it->second.get());
		}

		template <std::derived_from<Module> M>
		[[nodiscard]] bool HasImpl() const noexcept
		{
			return m_ModuleLookup.contains(std::type_index(typeid(M)));
		}

		void ClearPending() noexcept;

		std::vector<PendingEntry> m_PendingModules;
		std::vector<std::shared_ptr<Module>> m_InitializedModules;
		std::unordered_map<std::type_index, std::shared_ptr<Module>> m_ModuleLookup;
	};
}
