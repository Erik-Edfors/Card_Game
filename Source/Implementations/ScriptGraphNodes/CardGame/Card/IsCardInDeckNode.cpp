#include "IsCardInDeckNode.h"

#include <Implementations/CardGame/Game.h>

namespace nodes
{
	IsCardInDeckNode::IsCardInDeckNode() :
		myCardIn(nullptr),
		myPlayerIn(nullptr),
		myResultOut(nullptr)
	{
	}
	IsCardInDeckNode::~IsCardInDeckNode()
	{
	}

	void IsCardInDeckNode::OnInit()
	{
		myCardIn = AddPin<scriptgraph::ValueInputPin<cardgame::CardID>>("Card");
		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myResultOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Result");

		myCardIn->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myPlayerIn->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
		myResultOut->SetDefaultValue(false);

		myResultOut->SetCallback(&Evaluator, this);
	}

	bool IsCardInDeckNode::Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue)
	{
		IsCardInDeckNode& node = *reinterpret_cast<IsCardInDeckNode*>(aData.UserData);

		cardgame::Game* game = node.GetGame();
		if (game == nullptr)
		{
			//TODO: Log invalid state.
			return false;
		}

		cardgame::CardID cardId;
		if (not node.myCardIn->Evaluate(&cardId))
		{
			return false;
		}

		cardgame::PlayerID playerId;
		if (not node.myPlayerIn->Evaluate(&playerId))
		{
			return false;
		}

		const cardgame::Card* card = game->GetCard(cardId);
		if (card == nullptr)
		{
			return false;
		}

		*outValue = card->IsInDeck(playerId);
		return true;
	}
}
