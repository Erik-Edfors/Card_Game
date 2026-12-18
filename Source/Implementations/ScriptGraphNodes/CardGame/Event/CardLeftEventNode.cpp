#include "CardLeftEventNode.h"

namespace nodes
{
	CardLeftEventNode::CardLeftEventNode() :
		myCardOut(nullptr),
		myLocationOut(nullptr)
	{
	}
	CardLeftEventNode::~CardLeftEventNode()
	{
	}

	void CardLeftEventNode::OnInit()
	{
		EventNode::OnInit();

		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");
	}

	void CardLeftEventNode::OnEvent(const cardgame::Game::EventCardLeft& aData)
	{
		myCardOut->SetDefaultValue(aData.Card);
		myLocationOut->SetDefaultValue(aData.Location);
	}
}
