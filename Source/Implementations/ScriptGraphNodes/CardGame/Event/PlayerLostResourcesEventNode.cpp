#include "PlayerLostResourcesEventNode.h"

namespace nodes
{
	PlayerLostResourcesEventNode::PlayerLostResourcesEventNode() :
		myPlayerOut(nullptr),
		mySourceOut(nullptr),
		myAmountOut(nullptr)
	{
	}
	PlayerLostResourcesEventNode::~PlayerLostResourcesEventNode()
	{
	}

	void PlayerLostResourcesEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
		mySourceOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Source");
		myAmountOut = AddPin<scriptgraph::ValueOutputPin<int>>("Amount");

		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
		mySourceOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myAmountOut->SetDefaultValue(0);
	}
	void PlayerLostResourcesEventNode::OnEvent(const cardgame::Game::EventPlayerLostResources& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
		mySourceOut->SetDefaultValue(aData.Source);
		myAmountOut->SetDefaultValue(static_cast<int>(aData.Amount));
	}
}