#include "Shared.pch.h"
#include "ScriptedCard.h"

#include <Implementations/CardGame/Game.h>

#include <Core/Engine/Resources/ScriptGraphResource.h>

#include <Core/ScriptGraph/ScriptGraph.h>

#include <Core/Assets/AssetManager.h>

#include <Implementations/ScriptGraphNodes/Nodes.h>


namespace shared
{
	ScriptedCard::ScriptedCard(scriptgraph::Context* aContext, const CardResource& aResource) :
		myContext(aContext),
		myName(aResource.Name),
		myDesc(aResource.Description),
		myCost(aResource.Cost),
		myScriptGraphId(aResource.ScriptGraph)
	{
	}
	ScriptedCard::~ScriptedCard()
	{
	}

	cardgame::ResourceCount ScriptedCard::GetPlayCost() const
	{
		return myCost;
	}
	bool ScriptedCard::CanBePlayed() const
	{
		//TODO: use script to determine.
		return IsInHand();
	}
	const char* ScriptedCard::GetName() const
	{
		return myName.c_str();
	}
	const char* ScriptedCard::GetDescription() const
	{
		return myDesc.c_str();
	}

	void ScriptedCard::OnInit()
	{
		myScriptGraph = std::make_unique<scriptgraph::ScriptGraph>(myContext);

		const ScriptGraphResource* scriptGraphAsset = assets::AssetManager::GetRegistry<ScriptGraphResource>().Get(myScriptGraphId);
		if (scriptGraphAsset == nullptr)
		{
			//TODO: Log error.
			return;
		}

		if (not myScriptGraph->Load(scriptGraphAsset->FilePath))
		{
			//TODO: Log error.
			return;
		}

		// Setting up ScriptGraph constants.
		myScriptGraph->GetBlackboard().Set<cardgame::Game*>("CARD_GAME_PTR", &GetGame());
		myScriptGraph->GetBlackboard().Set<cardgame::CardID>("CARD_ID", GetID());

		BeginListen(cardgame::Game::EVENT_TASK_FINISHED);
		BeginListen(cardgame::Game::EVENT_CARD_ENTERED);
		BeginListen(cardgame::Game::EVENT_CARD_LEFT);
		BeginListen(cardgame::Game::EVENT_CARD_MOVED);
		BeginListen(cardgame::Game::EVENT_CARD_PLAYED);
		BeginListen(cardgame::Game::EVENT_CARD_CREATED);
		BeginListen(cardgame::Game::EVENT_CARD_REMOVED);
		BeginListen(cardgame::Game::EVENT_TURN_BEGIN);
		BeginListen(cardgame::Game::EVENT_TURN_END);
		BeginListen(cardgame::Game::EVENT_LOCATION_CREATED);
		BeginListen(cardgame::Game::EVENT_LOCATION_REMOVED);
		BeginListen(cardgame::Game::EVENT_PLAYER_CREATED);
		BeginListen(cardgame::Game::EVENT_PLAYER_REMOVED);
		BeginListen(cardgame::Game::EVENT_PLAYER_HEALED);
		BeginListen(cardgame::Game::EVENT_PLAYER_DAMAGED);
		BeginListen(cardgame::Game::EVENT_PLAYER_HEALTH_CHANGED);
		BeginListen(cardgame::Game::EVENT_PLAYER_NAME_CHANGED);
		BeginListen(cardgame::Game::EVENT_PLAYER_GAINED_RESOURCES);
		BeginListen(cardgame::Game::EVENT_PLAYER_LOST_RESOURCES);
		BeginListen(cardgame::Game::EVENT_PLAYER_RESOURCES_CHANGED);
	}
	bool ScriptedCard::OnEvent(CommonUtilities::StringHash aEvent, const std::any& aData)
	{
		switch (aEvent)
		{
		case cardgame::Game::EVENT_TASK_FINISHED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventTaskFinished>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_ENTERED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardEntered>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_LEFT:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardLeft>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_MOVED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardMoved>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_PLAYED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardPlayed>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_CREATED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardCreated>(aData));
			return true;
		case cardgame::Game::EVENT_CARD_REMOVED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardRemoved>(aData));
			return true;
		case cardgame::Game::EVENT_TURN_BEGIN:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventTurnBegin>(aData));
			return true;
		case cardgame::Game::EVENT_TURN_END:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventTurnEnd>(aData));
			return true;
		case cardgame::Game::EVENT_LOCATION_CREATED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventLocationCreated>(aData));
			return true;
		case cardgame::Game::EVENT_LOCATION_REMOVED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventLocationRemoved>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_CREATED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventCardCreated>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_REMOVED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerRemoved>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_HEALED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerHealed>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_DAMAGED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerDamaged>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_HEALTH_CHANGED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerHealthChanged>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_NAME_CHANGED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerNameChanged>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_GAINED_RESOURCES:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerGainedResources>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_LOST_RESOURCES:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerLostResources>(aData));
			return true;
		case cardgame::Game::EVENT_PLAYER_RESOURCES_CHANGED:
			myScriptGraph->InvokeEvent(aEvent, std::any_cast<cardgame::Game::EventPlayerResourcesChanged>(aData));
			return true;
		}

		return false;
	}
}
