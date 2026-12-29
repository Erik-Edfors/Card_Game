#include "Shared.pch.h"
#include "ResourceCard.h"
#include <Implementations/CardGame/Game.h>

namespace shared
{
	ResourceCard::ResourceCard()
	{
	}

	ResourceCard::~ResourceCard()
	{
	}

	cardgame::ResourceCount ResourceCard::GetPlayCost() const
	{
		return 0;
	}

	bool ResourceCard::CanBePlayed() const
	{
		return IsInHand();
	}

	const char* ResourceCard::GetName() const
	{
		return "Resource";
	}

	const char* ResourceCard::GetDescription() const
	{
		return "Add 1 RP at the Beginning of your Turn.";
	}

	void ResourceCard::OnInit()
	{
		BeginListen(cardgame::Game::EVENT_TURN_BEGIN);
	}

	bool ResourceCard::OnEvent(CommonUtilities::StringHash aEvent, const CommonUtilities::Something& aData)
	{
		aData;

		switch (aEvent)
		{
		case cardgame::Game::EVENT_TURN_BEGIN:
		{
			const cardgame::Game::EventTurnBegin& data = *aData.Get<cardgame::Game::EventTurnBegin>();

			if (data.Player == GetOwner() && IsInPlay() && RepeatLock("TURN_BEGIN"))
			{
				cardgame::AddPlayerResourcesCommand command = {
					.Source = GetID(),
					.Target = GetOwner(),
					.Amount = 1
				};
				
				return Do(GetGame(), command);
			}
		}
		break;
		}

		return false;
	}
}