#include "CardMovedEventNode.h"

namespace nodes
{
	CardMovedEventNode::CardMovedEventNode() :
		myCardOut(nullptr),
		myFromOut(nullptr),
		myToOut(nullptr)
	{
	}
	CardMovedEventNode::~CardMovedEventNode()
	{
	}

	void CardMovedEventNode::OnInit()
	{
		EventNode::OnInit();

		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");
		myFromOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("From");
		myToOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("To");
	}

	void CardMovedEventNode::OnEvent(const cardgame::Game::EventCardMoved& aData)
	{
		myCardOut->SetDefaultValue(aData.Card);
		myFromOut->SetDefaultValue(aData.From);
		myToOut->SetDefaultValue(aData.To);
	}
}
