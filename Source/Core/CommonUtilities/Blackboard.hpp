#pragma once
#include "Something.hpp"
#include "StringHash.hpp"

#include <unordered_map>

namespace CommonUtilities
{
	template<class _KeyTy, class _Hasher = std::hash<_KeyTy>>
	class TBlackboard
	{
	public:
		using key_type = _KeyTy;
		using hasher = _Hasher;

		TBlackboard();
		~TBlackboard();

		// Gets an existing variable and if unable to, returns nullptr.
		template<class _ValueTy>
		_ValueTy* Get(const key_type& aKey) noexcept;

		// Tries to get an existing variable, if unable to allocates it, and if unable to do that, returns nullptr.
		template<class _ValueTy>
		_ValueTy* Access(const key_type& aKey) noexcept;

		// Sets a variable, overwriting any already existing value if they exist.
		template<class _ValueTy>
		void Set(const key_type&, const _ValueTy& aValue) noexcept(std::is_nothrow_copy_constructible_v<_ValueTy>);
		// Sets a variable, overwriting any already existing value if they exist.
		template<class _ValueTy>
		void Set(const key_type&, _ValueTy&& aValue) noexcept(std::is_nothrow_move_constructible_v<_ValueTy>);

		// Erases a variable.
		bool Erase(const key_type& aKey) noexcept;

	private:
		std::unordered_map<key_type, CommonUtilities::Something> myItems;
	};

	using Blackboard = TBlackboard<CommonUtilities::StringHash>;



	template<class _KeyTy, class _Hasher>
	inline TBlackboard<_KeyTy, _Hasher>::TBlackboard()
	{
	}
	template<class _KeyTy, class _Hasher>
	inline TBlackboard<_KeyTy, _Hasher>::~TBlackboard()
	{
	}

	template<class _KeyTy, class _Hasher>
	template<class _ValueTy>
	inline _ValueTy* TBlackboard<_KeyTy, _Hasher>::Get(const key_type& aKey) noexcept
	{
		auto it = myItems.find(aKey);
		if (it == myItems.end())
		{
			return nullptr;
		}

		return it->second.Get<_ValueTy>();
	}

	template<class _KeyTy, class _Hasher>
	template<class _ValueTy>
	inline _ValueTy* TBlackboard<_KeyTy, _Hasher>::Access(const key_type& aKey) noexcept
	{
		CommonUtilities::Something& value = myItems[aKey];
		if (value.IsNull())
		{
			value = _ValueTy();
		}
		return value.Get<_ValueTy>();
	}

	template<class _KeyTy, class _Hasher>
	inline bool TBlackboard<_KeyTy, _Hasher>::Erase(const key_type& aKey) noexcept
	{
		return myItems.erase(aKey) != 0;
	}

	template<class _KeyTy, class _Hasher>
	template<class _ValueTy>
	inline void TBlackboard<_KeyTy, _Hasher>::Set(const key_type& aKey, const _ValueTy& aValue) noexcept(std::is_nothrow_copy_constructible_v<_ValueTy>)
	{
		myItems[aKey] = aValue;
	}
	template<class _KeyTy, class _Hasher>
	template<class _ValueTy>
	inline void TBlackboard<_KeyTy, _Hasher>::Set(const key_type& aKey, _ValueTy&& aValue) noexcept(std::is_nothrow_move_constructible_v<_ValueTy>)
	{
		myItems[aKey] = std::move(aValue);
	}
}