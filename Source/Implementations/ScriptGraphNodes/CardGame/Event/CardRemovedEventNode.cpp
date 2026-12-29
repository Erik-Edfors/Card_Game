#include "CardRemovedEventNode.h"

namespace nodes
{
	CardRemovedEventNode::CardRemovedEventNode() :
		myCardOut(nullptr)
	{
	}
	CardRemovedEventNode::~CardRemovedEventNode()
	{
	}

	void CardRemovedEventNode::OnInit()
	{
		EventNode::OnInit();

		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");

		myCardOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
	}
	void CardRemovedEventNode::OnEvent(const cardgame::Game::EventCardRemoved& aData)
	{
		myCardOut->SetDefaultValue(aData.Card);
	}
}