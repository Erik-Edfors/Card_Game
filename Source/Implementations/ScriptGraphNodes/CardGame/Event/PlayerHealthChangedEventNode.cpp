#include "PlayerHealthChangedEventNode.h"

namespace nodes
{
	PlayerHealthChangedEventNode::PlayerHealthChangedEventNode() :
		myPlayerOut(nullptr),
		mySourceOut(nullptr),
		myAmountOut(nullptr)
	{
	}
	PlayerHealthChangedEventNode::~PlayerHealthChangedEventNode()
	{
	}

	void PlayerHealthChangedEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
		mySourceOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Source");
		myAmountOut = AddPin<scriptgraph::ValueOutputPin<int>>("Amount");

		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
		mySourceOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myAmountOut->SetDefaultValue(0);
	}
	void PlayerHealthChangedEventNode::OnEvent(const cardgame::Game::EventPlayerHealthChanged& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
		mySourceOut->SetDefaultValue(aData.Source);
		myAmountOut->SetDefaultValue(static_cast<int>(aData.Amount));
	}
}