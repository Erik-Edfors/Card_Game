#include "DiscardCardNode.h"
#include <Core/ScriptGraph/ScriptGraph.h>

#include <Implementations/CardGame/Game.h>

namespace nodes
{
	DiscardCardNode::DiscardCardNode() :
		myFlowIn(nullptr),
		myCardIn(nullptr),
		myFlowOut(nullptr),
		mySucceededOut(nullptr)
	{
	}
	DiscardCardNode::~DiscardCardNode()
	{
	}

	void DiscardCardNode::OnInit()
	{
		myFlowIn = AddPin<scriptgraph::FlowInputPin>("In");
		myFlowOut = AddPin<scriptgraph::FlowOutputPin>("Out");

		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		mySucceededOut->SetDefaultValue(false);

		myFlowIn->SetCallback(&Executor, this);
	}

	void DiscardCardNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		DiscardCardNode& node = *reinterpret_cast<DiscardCardNode*>(aData.UserData);

		cardgame::Game* game = node.GetGame();
		if (game == nullptr)
		{
			//TODO: Log error.
			return;
		}

		bool succeeded = false;

		cardgame::CardID cardId;
		if (node.myCardIn->Evaluate(&cardId))
		{
			const cardgame::Card* card = game->GetCard(cardId);
			if (card != nullptr)
			{
				const cardgame::Player* owner = game->GetPlayer(card->GetOwner());
				if (owner != nullptr)
				{
					cardgame::Command command = {
						.Type = cardgame::COMMAND_MOVE_CARD,
						.Command = {
							.MoveCard = {
								.Card = cardId,
								.Location = owner->GetDiscardLocation()
							}
						}
					};

					succeeded = game->PushCommand(command);
				}
			}
		}

		node.mySucceededOut->SetDefaultValue(succeeded);
		node.myFlowOut->Invoke();
	}
}
