#include "RemoveCardCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	RemoveCardCommandNode::RemoveCardCommandNode() :
		myCardIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	RemoveCardCommandNode::~RemoveCardCommandNode()
	{
	}

	void RemoveCardCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		mySucceededOut->SetDefaultValue(false);
	}

	void RemoveCardCommandNode::OnExec()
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

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_REMOVE_CARD,
			.Command = {
				.RemoveCard = {
					.Card = cardId
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
