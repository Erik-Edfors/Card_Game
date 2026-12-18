#include "DamagePlayerCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	DamagePlayerCommandNode::DamagePlayerCommandNode() :
		myPlayerIn(nullptr),
		mySourceIn(nullptr),
		myAmountIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	DamagePlayerCommandNode::~DamagePlayerCommandNode()
	{
	}

	void DamagePlayerCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		mySourceIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Source");
		myAmountIn = AddPin<scriptgraph::ValueInputPin<int>>("Amount");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void DamagePlayerCommandNode::OnExec()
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
			.Type = cardgame::COMMAND_DAMAGE_PLAYER,
			.Command = {
				.DamagePlayer = {
					.Source = cardId,
					.Target = playerId,
					.Amount = amount
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
