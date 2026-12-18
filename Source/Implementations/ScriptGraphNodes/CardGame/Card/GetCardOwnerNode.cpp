#include "GetCardOwnerNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	GetCardOwnerNode::GetCardOwnerNode() :
		myCardIn(nullptr),
		myPlayerOut(nullptr)
	{
	}
	GetCardOwnerNode::~GetCardOwnerNode()
	{
	}

	void GetCardOwnerNode::OnInit()
	{
		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);

		myPlayerOut->SetCallback(&Evaluator, this);
	}

	bool GetCardOwnerNode::Evaluator(const scriptgraph::ValueOutputPin<cardgame::PlayerID>::EvaluationCallbackData& aData, cardgame::PlayerID* outValue)
	{
		GetCardOwnerNode& node = *reinterpret_cast<GetCardOwnerNode*>(aData.UserData);

		cardgame::Game* game = node.GetGame();
		if (game == nullptr)
		{
			//TODO: Log error.
			return false;
		}

		cardgame::CardID cardId = cardgame::INVALID_CARD_ID;
		if (not node.myCardIn->Evaluate(&cardId))
		{
			return false;
		}

		const cardgame::Card* card = game->GetCard(cardId);
		if (card == nullptr)
		{
			return false;
		}

		*outValue = card->GetOwner();

		return true;
	}
}
