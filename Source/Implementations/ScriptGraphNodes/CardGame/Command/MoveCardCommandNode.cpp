#include "MoveCardCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	MoveCardCommandNode::MoveCardCommandNode() : 
		myCardIn(nullptr),
		myLocationIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	MoveCardCommandNode::~MoveCardCommandNode()
	{
	}

	void MoveCardCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		myLocationIn = AddPin<scriptgraph::ValueInputPin<cardgame::LocationID>>("Location");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myLocationIn->SetDefaultValue(cardgame::INVALID_LOCATION_ID);
		mySucceededOut->SetDefaultValue(false);
	}

	void MoveCardCommandNode::OnExec()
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

		cardgame::LocationID locationId;
		if (not myLocationIn->Evaluate(&locationId))
		{
			//TODO: Log error.
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_MOVE_CARD,
			.Command = {
				.MoveCard = {
					.Card = cardId,
					.Location = locationId
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
