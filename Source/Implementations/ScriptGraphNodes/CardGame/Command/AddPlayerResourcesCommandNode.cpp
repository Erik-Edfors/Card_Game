#include "AddPlayerResourcesCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	AddPlayerResourcesCommandNode::AddPlayerResourcesCommandNode() :
		myPlayerIn(nullptr),
		mySourceIn(nullptr),
		myAmountIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	AddPlayerResourcesCommandNode::~AddPlayerResourcesCommandNode()
	{
	}

	void AddPlayerResourcesCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		mySourceIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Source");
		myAmountIn = AddPin<scriptgraph::ValueInputPin<int>>("Amount");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void AddPlayerResourcesCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();

		if (game == nullptr)
		{
			return;
		}

		cardgame::PlayerID playerId;
		if (not myPlayerIn->Evaluate(&playerId))
		{
			return;
		}

		cardgame::CardID cardId;
		if (not mySourceIn->Evaluate(&cardId))
		{
			return;
		}

		int amount;
		if (not myAmountIn->Evaluate(&amount))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_ADD_PLAYER_RESOURCES,
			.Command = {
				.AddPlayerResources = {
					.Source = cardId,
					.Target = playerId,
					.Amount = amount
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
