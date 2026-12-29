#include "PlayerRemovedEventNode.h"

namespace nodes
{
	PlayerRemovedEventNode::PlayerRemovedEventNode() :
		myPlayerOut(nullptr)
	{
	}
	PlayerRemovedEventNode::~PlayerRemovedEventNode()
	{
	}

	void PlayerRemovedEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");

		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);
	}
	void PlayerRemovedEventNode::OnEvent(const cardgame::Game::EventPlayerRemoved& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
	}
}