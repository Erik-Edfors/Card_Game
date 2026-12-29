#pragma once
#include <type_traits>
#include <typeindex>

namespace CommonUtilities
{
	class Something
	{
	public:
		Something() noexcept;

		Something(const Something& aHolder);
		Something(Something&& aHolder) noexcept;

		template<class _Ty>
			requires(std::is_copy_assignable_v<_Ty> && std::is_same_v<_Ty, std::remove_cv_t<std::remove_reference_t<_Ty>>>)
		Something(const _Ty& aValue) noexcept(std::is_nothrow_copy_assignable_v<_Ty>);
		template<class _Ty>
			requires(std::is_move_assignable_v<_Ty> && std::is_same_v<_Ty, std::remove_cv_t<std::remove_reference_t<_Ty>>>)
		Something(_Ty&& aValue) noexcept(std::is_nothrow_move_assignable_v<_Ty>);

		void Reset();

		bool IsNull() const noexcept;

		template<class _Ty>
		_Ty* Get() noexcept;
		template<class _Ty>
		const _Ty* Get() const noexcept;

		bool IsType(const std::type_info& aType) const noexcept;

		template<class _Ty>
		bool IsType() const noexcept;

		Something& operator=(const Something& aHolder);
		Something& operator=(Something&& aHolder) noexcept;

		template<class _Ty>
			requires(std::is_copy_assignable_v<_Ty>)
		Something& operator=(const _Ty& aValue);
		template<class _Ty>
			requires(std::is_move_assignable_v<_Ty>)
		Something& operator=(_Ty&& aValue);

	private:
		using DestructorFunc = void(*)(void* aPtr);
		using CopyFunc = void(*)(const void* aFrom, void* aTo);

		struct _Data
		{
			size_t mySize;
			const std::type_info* myTypeInfo;

			DestructorFunc myDestructor;
			CopyFunc myCopy;
		};

		template<class _Ty>
		static void Destroy(void* aValue);

		template<class _Ty>
		static void Copy(const void* aFrom, void* aTo);

		template<class _Ty>
		void CopyAllocateData(const _Ty& aValue);
		template<class _Ty>
		void MoveAllocateData(_Ty&& aValue);
		void ReleaseData();

		void CopyAssignData(_Data* aData);
		void MoveAssignData(_Data* aData) noexcept;

		static void* GetValue(_Data* aData) noexcept;
		static const void* GetValue(const _Data* aData) noexcept;

		template<class _Ty>
			requires(std::is_copy_assignable_v<_Ty>)
		void AssignMethods();
		template<class _Ty>
			requires(not std::is_copy_assignable_v<_Ty>)
		void AssignMethods();

		_Data* myData;
	};

	inline Something::Something() noexcept :
		myData(nullptr)
	{
	}

	inline Something::Something(const Something& aHolder) :
		myData(nullptr)
	{
		CopyAssignData(aHolder.myData);
	}
	inline Something::Something(Something&& aHolder) noexcept :
		myData(nullptr)
	{
		MoveAssignData(aHolder.myData);
		aHolder.myData = nullptr;
	}

	template<class _Ty>
		requires(std::is_copy_assignable_v<_Ty> && std::is_same_v<_Ty, std::remove_cv_t<std::remove_reference_t<_Ty>>>)
	inline Something::Something(const _Ty& aValue) noexcept(std::is_nothrow_copy_assignable_v<_Ty>) :
		myData(nullptr)
	{
		CopyAllocateData<_Ty>(aValue);
	}
	template<class _Ty>
		requires(std::is_move_assignable_v<_Ty> && std::is_same_v<_Ty, std::remove_cv_t<std::remove_reference_t<_Ty>>>)
	inline Something::Something(_Ty&& aValue) noexcept(std::is_nothrow_move_assignable_v<_Ty>) :
		myData(nullptr)
	{
		MoveAllocateData<_Ty>(std::move(aValue));
	}

	inline void Something::Reset()
	{
		if (not IsNull())
		{
			ReleaseData();
		}
	}

	inline bool Something::IsNull() const noexcept
	{
		return myData == nullptr;
	}

	template<class _Ty>
	inline _Ty* Something::Get() noexcept
	{
		if (IsType<_Ty>())
		{
			return reinterpret_cast<_Ty*>(GetValue(myData));
		}
		return nullptr;
	}
	template<class _Ty>
	inline const _Ty* Something::Get() const noexcept
	{
		if (IsType<_Ty>())
		{
			return reinterpret_cast<const _Ty*>(GetValue(myData));
		}
		return nullptr;
	}

	inline bool Something::IsType(const std::type_info& aType) const noexcept
	{
		return not IsNull() && myData->myTypeInfo == &aType;
	}

	template<class _Ty>
	inline bool Something::IsType() const noexcept
	{
		return IsType(typeid(_Ty));
	}

	inline Something& Something::operator=(const Something& aHolder)
	{
		if (not IsNull())
		{
			if (not aHolder.IsNull() && myData->myTypeInfo == aHolder.myData->myTypeInfo)
			{
				// Both contain same type, so destructor and copy is called without reallocating memory.
				myData->myDestructor(GetValue(myData));
				myData->myCopy(GetValue(aHolder.myData), GetValue(myData));
			}
			else
			{
				// aHolder does not contain the same type, so this is reset and assigned a copy.
				Reset();
				CopyAssignData(aHolder.myData);
			}
		}
		else
		{
			// Already null, no need to reset or call destructor.
			CopyAssignData(aHolder.myData);
		}
		return *this;
	}

	inline Something& Something::operator=(Something&& aHolder) noexcept
	{
		Reset();
		MoveAssignData(aHolder.myData);
		aHolder.myData = nullptr;
		return *this;
	}

	template<class _Ty>
		requires(std::is_copy_assignable_v<_Ty>)
	inline Something& Something::operator=(const _Ty& aValue)
	{
		Reset();
		CopyAllocateData<_Ty>(aValue);
		return *this;
	}
	template<class _Ty>
		requires(std::is_move_assignable_v<_Ty>)
	inline Something& Something::operator=(_Ty&& aValue)
	{
		Reset();
		MoveAllocateData<_Ty>(std::move(aValue));
		return *this;
	}

	template<class _Ty>
	inline void Something::Destroy(void* aValue)
	{
		_Ty* value = reinterpret_cast<_Ty*>(aValue);
		value->~_Ty();
	}
	template<class _Ty>
	inline void Something::Copy(const void* aFrom, void* aTo)
	{
		const _Ty* from = reinterpret_cast<const _Ty*>(aFrom);
		_Ty* to = reinterpret_cast<_Ty*>(aTo);

		new (to) _Ty(*from);
	}

	template<class _Ty>
	inline void Something::CopyAllocateData(const _Ty& aValue)
	{
		constexpr size_t dataSize = sizeof(_Data) + sizeof(_Ty);
		myData = reinterpret_cast<_Data*>(malloc(dataSize));
		myData->mySize = dataSize;
		myData->myTypeInfo = &typeid(_Ty);
		AssignMethods<_Ty>();

		new (GetValue(myData)) _Ty(aValue);
	}
	template<class _Ty>
	inline void Something::MoveAllocateData(_Ty&& aValue)
	{
		constexpr size_t dataSize = sizeof(_Data) + sizeof(_Ty);
		myData = reinterpret_cast<_Data*>(malloc(dataSize));
		myData->mySize = dataSize;
		myData->myTypeInfo = &typeid(_Ty);
		AssignMethods<_Ty>();

		new (GetValue(myData)) _Ty(std::move(aValue));
	}
	inline void Something::ReleaseData()
	{
		myData->myDestructor(GetValue(myData));
		free(myData);
		myData = nullptr;
	}

	inline void Something::CopyAssignData(_Data* aData)
	{
		if (aData != nullptr && aData->myCopy != nullptr)
		{
			myData = reinterpret_cast<_Data*>(malloc(aData->mySize));
			*myData = *aData;

			myData->myCopy(GetValue(aData), GetValue(myData));
		}
	}
	inline void Something::MoveAssignData(_Data* aData) noexcept
	{
		myData = aData;
	}

	inline void* Something::GetValue(_Data* aData) noexcept
	{
		constexpr size_t VALUE_OFFSET = sizeof(*aData);
		return reinterpret_cast<char*>(aData) + VALUE_OFFSET;
	}
	inline const void* Something::GetValue(const _Data* aData) noexcept
	{
		constexpr size_t VALUE_OFFSET = sizeof(*aData);
		return reinterpret_cast<const char*>(aData) + VALUE_OFFSET;
	}

	template<class _Ty>
		requires(std::is_copy_assignable_v<_Ty>)
	inline void Something::AssignMethods()
	{
		myData->myDestructor = &Destroy<_Ty>;
		myData->myCopy = &Copy<_Ty>;
	}
	template<class _Ty>
		requires(not std::is_copy_assignable_v<_Ty>)
	inline void Something::AssignMethods()
	{
		myData->myDestructor = &Destroy<_Ty>;
		myData->myCopy = nullptr;
	}
}