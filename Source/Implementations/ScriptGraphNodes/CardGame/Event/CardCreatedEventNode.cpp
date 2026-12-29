#include "CardCreatedEventNode.h"

namespace nodes
{
	CardCreatedEventNode::CardCreatedEventNode() : 
		myCardOut(nullptr),
		myLocationOut(nullptr)
	{
	}
	CardCreatedEventNode::~CardCreatedEventNode()
	{
	}

	void CardCreatedEventNode::OnInit()
	{
		EventNode::OnInit();

		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");

		myCardOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);
	}
	void CardCreatedEventNode::OnEvent(const cardgame::Game::EventCardCreated& aData)
	{
		myCardOut->SetDefaultValue(aData.Card);
		myLocationOut->SetDefaultValue(aData.Location);
	}
}