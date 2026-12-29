#include "Shared.pch.h"
#include "ScriptedCard.h"

#include <Implementations/CardGame/Game.h>

#include <Core/Engine/Resources/ScriptGraphResource.h>

#include <Core/ScriptGraph/ScriptGraph.h>

#include <Core/Assets/AssetManager.h>

#include <Implementations/ScriptGraphNodes/Nodes.h>

#include <Core/CommonUtilities/IO/MemoryWrapper.hpp>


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

	const assets::ResourceID& ScriptedCard::GetScriptGraphResourceId() const noexcept
	{
		return myScriptGraphId;
	}
	scriptgraph::ScriptGraph* ScriptedCard::GetScriptGraph() const noexcept
	{
		return myScriptGraph.get();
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

		CommonUtilities::MemoryReader reader(scriptGraphAsset->Data.get(), scriptGraphAsset->DataSize);
		if (not myScriptGraph->Load(reader))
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
	bool ScriptedCard::OnEvent(CommonUtilities::StringHash aEvent, const CommonUtilities::Something& aData)
	{
		myScriptGraph->InvokeEvent(aEvent, aData);

		return true;
	}
}
