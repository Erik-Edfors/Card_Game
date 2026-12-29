#include "PlayCardCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	PlayCardCommandNode::PlayCardCommandNode() :
		myCardIn(nullptr),
		myPlayerIn(nullptr),
		myIgnoreCostIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	PlayCardCommandNode::~PlayCardCommandNode()
	{
	}

	void PlayCardCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myIgnoreCostIn = AddPin<scriptgraph::ValueInputPin<bool>>("Ignore Cost");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myPlayerIn->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
		myIgnoreCostIn->SetDefaultValue(false);

		mySucceededOut->SetDefaultValue(false);
	}

	void PlayCardCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			//TODO: Log error.
			return;
		}

		cardgame::CardID cardId;
		if (not myCardIn->Evaluate(&cardId))
		{
			//TODO: Log error.
			return;
		}

		cardgame::PlayerID playerId;
		if (not myPlayerIn->Evaluate(&playerId))
		{
			//TODO: Log error.
			return;
		}

		bool ignoreCost;
		if (not myIgnoreCostIn->Evaluate(&ignoreCost))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_PLAY,
			.Command = {
				.Play = {
					.Player = playerId,
					.Card = cardId,
					.IgnoreCost = ignoreCost
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
