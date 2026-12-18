#include "HealPlayerCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	HealPlayerCommandNode::HealPlayerCommandNode() : 
		myPlayerIn(nullptr),
		mySourceIn(nullptr),
		myAmountIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	HealPlayerCommandNode::~HealPlayerCommandNode()
	{
	}

	void HealPlayerCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		mySourceIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Source");
		myAmountIn = AddPin<scriptgraph::ValueInputPin<int>>("Amount");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void HealPlayerCommandNode::OnExec()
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
			.Type = cardgame::COMMAND_HEAL_PLAYER,
			.Command = {
				.HealPlayer = {
					.Source = cardId,
					.Target = playerId,
					.Amount = amount
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
