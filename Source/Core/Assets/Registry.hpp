#pragma once
#include <type_traits>
#include <unordered_map>
#include <memory>

namespace assets
{
	template<class _KeyTy, class _ValueTy>
	class Registry
	{
	public:
		using key_type = _KeyTy;
		using value_type = _ValueTy;
		using pointer = value_type*;
		using const_pointer = const value_type*;

		Registry();
		~Registry();

		Registry(const Registry&) = delete;
		Registry(Registry&& aRegistry) noexcept(std::is_nothrow_move_assignable_v<_ValueTy>);

		void Register(const key_type& aKey, const value_type& aValue);
		void Register(const key_type& aKey, value_type&& aValue);

		const_pointer Get(const key_type& aKey) const noexcept;

		bool Contains(const key_type& aKey) const noexcept;

		template<class _Func>
		void ForEach(const _Func& aFunction) const;

		Registry& operator=(Registry&& aRegistry) noexcept(std::is_nothrow_move_assignable_v<_ValueTy>);

	private:
		std::unordered_map<key_type, std::unique_ptr<value_type>> myMap;
	};

	template<class _KeyTy, class _ValueTy>
	inline Registry<_KeyTy, _ValueTy>::Registry()
	{
	}
	template<class _KeyTy, class _ValueTy>
	inline Registry<_KeyTy, _ValueTy>::~Registry()
	{
	}

	template<class _KeyTy, class _ValueTy>
	inline Registry<_KeyTy, _ValueTy>::Registry(Registry&& aRegistry) noexcept(std::is_nothrow_move_assignable_v<_ValueTy>) :
		myMap(std::move(aRegistry.myMap))
	{
	}

	template<class _KeyTy, class _ValueTy>
	inline void Registry<_KeyTy, _ValueTy>::Register(const key_type& aKey, const value_type& aValue)
	{
		myMap.emplace(aKey, std::make_unique<value_type>(aValue));
	}

	template<class _KeyTy, class _ValueTy>
	inline void Registry<_KeyTy, _ValueTy>::Register(const key_type& aKey, value_type&& aValue)
	{
		myMap.emplace(aKey, std::make_unique<value_type>(std::move(aValue)));
	}

	template<class _KeyTy, class _ValueTy>
	inline typename Registry<_KeyTy, _ValueTy>::const_pointer Registry<_KeyTy, _ValueTy>::Get(const key_type& aKey) const noexcept
	{
		auto it = myMap.find(aKey);
		if (it != myMap.end())
		{
			return it->second.get();
		}
		return nullptr;
	}

	template<class _KeyTy, class _ValueTy>
	inline bool Registry<_KeyTy, _ValueTy>::Contains(const key_type& aKey) const noexcept
	{
		return myMap.contains(aKey);
	}

	template<class _KeyTy, class _ValueTy>
	template<class _Func>
	void Registry<_KeyTy, _ValueTy>::ForEach(const _Func& aFunction) const
	{
		for (auto& entry : myMap)
		{
			aFunction(entry.first, entry.second.get());
		}
	}

	template<class _KeyTy, class _ValueTy>
	inline Registry<_KeyTy, _ValueTy>& Registry<_KeyTy, _ValueTy>::operator=(Registry&& aRegistry) noexcept(std::is_nothrow_move_assignable_v<_ValueTy>)
	{
		myMap = std::move(aRegistry.myMap);
		return *this;
	}
}


//#include "AssetManager.h"
//#include "ResourceID.h"
//
//#include <filesystem>
//#include <unordered_map>
//
//namespace assets
//{
//	template<class _Ty>
//	class Registry
//	{
//	public:
//		size_t Load(const char* aNameSpace, const std::filesystem::path& aPath);
//		const _Ty* Get(const ResourceID& aResourceID);
//	protected:
//		virtual bool OnLoad(const std::filesystem::path& aPath, _Ty* outResult) = 0;
//	private:
//		std::unordered_map<ResourceID, std::unique_ptr<_Ty>> myResources;
//	};
//
//	template<class _Ty>
//	size_t Registry<_Ty>::Load(const char* aNameSpace, const std::filesystem::path& aPath)
//	{
//		size_t loaded = 0;
//		std::error_code error;
//		std::unique_ptr<_Ty> allocated = std::make_unique<_Ty>();
//
//		for (const auto& entry : std::filesystem::recursive_directory_iterator(aPath, error))
//		{
//			if (entry.is_regular_file())
//			{
//				ResourceID id = AssetManager::GetID(aNameSpace, entry.path().lexically_relative(aPath));
//				if (myResources.find(id) != myResources.end())
//				{
//					//TODO: Log collision.
//					continue;
//				}
//
//				if (OnLoad(AssetManager::NormalizeFilePath(entry.path()), allocated.get()))
//				{
//					myResources[id] = std::move(allocated);
//					allocated = std::make_unique<_Ty>();
//					++loaded;
//				}
//				else
//				{
//					//TODO: Log
//					*allocated = _Ty();
//				}
//			}
//		}
//		if (error)
//		{
//			//TODO: Log;
//			return loaded;
//		}
//		return loaded;
//	}
//
//	template<class _Ty>
//	const _Ty* Registry<_Ty>::Get(const ResourceID& aResourceID)
//	{
//		auto it = myResources.find(aResourceID);
//		if (it != myResources.end())
//		{
//			return it->second.get();
//		}
//		return nullptr;
//	}
//}