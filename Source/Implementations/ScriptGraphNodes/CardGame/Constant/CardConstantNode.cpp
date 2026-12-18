#include "CardConstantNode.h"
#include <Implementations/CardGame/Card.h>

namespace nodes
{
	CardConstantNode::CardConstantNode() : 
		myCardOut(nullptr)
	{
	}
	CardConstantNode::~CardConstantNode()
	{
	}

	void CardConstantNode::OnInit()
	{
		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");

		myCardOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myCardOut->SetCallback(&Evaluator, this);
	}

	bool CardConstantNode::Evaluator(const scriptgraph::ValueOutputPin<cardgame::CardID>::EvaluationCallbackData& aData, cardgame::CardID* outValue)
	{
		CardConstantNode& node = *reinterpret_cast<CardConstantNode*>(aData.UserData);

		const cardgame::Card* card = node.GetCard();
		if (card == nullptr)
		{
			return false;
		}

		*outValue = card->GetID();

		return true;
	}
}
