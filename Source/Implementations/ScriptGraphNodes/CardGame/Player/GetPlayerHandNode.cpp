#include "GetPlayerHandNode.h"

#include <Implementations/CardGame/Game.h>

namespace nodes
{
	GetPlayerHandNode::GetPlayerHandNode() :
		myPlayerIn(nullptr),
		myLocationOut(nullptr)
	{
	}
	GetPlayerHandNode::~GetPlayerHandNode()
	{
	}

	void GetPlayerHandNode::OnInit()
	{
		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");

		myPlayerIn->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);

		myLocationOut->SetCallback(&Evaluator, this);
	}

	bool GetPlayerHandNode::Evaluator(const scriptgraph::ValueOutputPin<cardgame::LocationID>::EvaluationCallbackData& aData, cardgame::LocationID* outValue)
	{
		GetPlayerHandNode& node = *reinterpret_cast<GetPlayerHandNode*>(aData.UserData);

		cardgame::PlayerID playerId = cardgame::INVALID_PLAYER_ID;
		if (not node.myPlayerIn->Evaluate(&playerId))
		{
			return false;
		}

		cardgame::Game* game = node.GetGame();
		if (game == nullptr)
		{
			//TODO: Log error.
			return false;
		}

		const cardgame::Player* player = game->GetPlayer(playerId);
		if (player == nullptr)
		{
			return false;
		}

		*outValue = player->GetHandLocation();

		return true;
	}
}
