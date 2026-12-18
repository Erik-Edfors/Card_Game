#pragma once
#include "Defines.h"
#include "Card.h"

#include <Core/CommonUtilities/Something.hpp>

#include <memory>

namespace cardgame
{
	class Game;

	class CardFactory
	{
	public:
		using CardConstructor = std::unique_ptr<Card>(*)(const CommonUtilities::Something& aUserData);

		CardFactory();
		~CardFactory();

		std::unique_ptr<Card> CreateCard(CardFactoryID aFactoryID);

		template<class _CardTy>
		void RegisterCard(CardFactoryID aID);

		template<class _CardTy>
		void RegisterCard(CardFactoryID aID, CardConstructor aConstructor, const CommonUtilities::Something& aUserData = nullptr);
		template<class _CardTy>
		void RegisterCard(CardFactoryID aID, CardConstructor aConstructor, CommonUtilities::Something&& aUserData);

	private:
		struct _ConstructorEntry
		{
			CardConstructor Constructor;
			CommonUtilities::Something UserData;
		};

		template<class _CardTy>
		static std::unique_ptr<Card> ConstructCard(const CommonUtilities::Something& aUserData);


		std::unordered_map<CardFactoryID, _ConstructorEntry> myConstructors;
	};

	template<class _CardTy>
	inline void CardFactory::RegisterCard(CardFactoryID aID)
	{
		RegisterCard<_CardTy>(aID, &ConstructCard<_CardTy>);
	}

	template<class _CardTy>
	inline void CardFactory::RegisterCard(CardFactoryID aID, CardConstructor aConstructor, const CommonUtilities::Something& aUserData)
	{
		myConstructors[aID] = _ConstructorEntry{
			.Constructor = aConstructor,
			.UserData = aUserData
		};
	}
	template<class _CardTy>
	inline void CardFactory::RegisterCard(CardFactoryID aID, CardConstructor aConstructor, CommonUtilities::Something&& aUserData)
	{
		myConstructors[aID] = _ConstructorEntry{
			.Constructor = aConstructor,
			.UserData = std::move(aUserData)
		};
	}

	template<class _CardTy>
	inline std::unique_ptr<Card> CardFactory::ConstructCard(const CommonUtilities::Something& aUserData)
	{
		aUserData;

		_CardTy* card = new _CardTy();
		return std::unique_ptr<Card>(card);
	}
}