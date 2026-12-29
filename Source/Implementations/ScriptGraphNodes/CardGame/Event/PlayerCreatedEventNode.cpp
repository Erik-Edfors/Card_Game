#include "PlayerCreatedEventNode.h"

namespace nodes
{
	PlayerCreatedEventNode::PlayerCreatedEventNode() :
		myPlayerOut(nullptr)
	{
	}
	PlayerCreatedEventNode::~PlayerCreatedEventNode()
	{
	}

	void PlayerCreatedEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");

		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
	}
	void PlayerCreatedEventNode::OnEvent(const cardgame::Game::EventPlayerCreated& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
	}
}