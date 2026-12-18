#include "GetCardLocationNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	GetCardLocationNode::GetCardLocationNode() :
		myCardIn(nullptr),
		myLocationOut(nullptr)
	{
	}
	GetCardLocationNode::~GetCardLocationNode()
	{
	}

	void GetCardLocationNode::OnInit()
	{
		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);

		myLocationOut->SetCallback(&Evaluator, this);
	}

	bool GetCardLocationNode::Evaluator(const scriptgraph::ValueOutputPin<cardgame::LocationID>::EvaluationCallbackData& aData, cardgame::LocationID* outValue)
	{
		GetCardLocationNode& node = *reinterpret_cast<GetCardLocationNode*>(aData.UserData);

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

		*outValue = card->GetLocation();

		return true;
	}
}
