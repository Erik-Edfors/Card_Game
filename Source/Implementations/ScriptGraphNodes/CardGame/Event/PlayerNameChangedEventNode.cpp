#include "PlayerNameChangedEventNode.h"

namespace nodes
{
	PlayerNameChangedEventNode::PlayerNameChangedEventNode() :
		myPlayerOut(nullptr)
	{
	}
	PlayerNameChangedEventNode::~PlayerNameChangedEventNode()
	{
	}

	void PlayerNameChangedEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");

		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
	}
	void PlayerNameChangedEventNode::OnEvent(const cardgame::Game::EventPlayerNameChanged& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
	}
}