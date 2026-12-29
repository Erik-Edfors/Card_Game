#include "LocationCreatedEventNode.h"

namespace nodes
{
	LocationCreatedEventNode::LocationCreatedEventNode() :
		myLocationOut(nullptr)
	{
	}
	LocationCreatedEventNode::~LocationCreatedEventNode()
	{
	}

	void LocationCreatedEventNode::OnInit()
	{
		EventNode::OnInit();

		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");

		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);
	}
	void LocationCreatedEventNode::OnEvent(const cardgame::Game::EventLocationCreated& aData)
	{
		myLocationOut->SetDefaultValue(aData.Location);
	}
}