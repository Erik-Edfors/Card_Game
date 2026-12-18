#include "CardEnteredEventNode.h"

namespace nodes
{
	CardEnteredEventNode::CardEnteredEventNode() :
		myCardOut(nullptr),
		myLocationOut(nullptr)
	{
	}
	CardEnteredEventNode::~CardEnteredEventNode()
	{
	}

	void CardEnteredEventNode::OnInit()
	{
		EventNode::OnInit();

		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");
	}

	void CardEnteredEventNode::OnEvent(const cardgame::Game::EventCardEntered& aData)
	{
		myCardOut->SetDefaultValue(aData.Card);
		myLocationOut->SetDefaultValue(aData.Location);
	}
}
