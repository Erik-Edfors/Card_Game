#include "LocationRemovedEventNode.h"

namespace nodes
{
	LocationRemovedEventNode::LocationRemovedEventNode() :
		myLocationOut(nullptr)
	{
	}
	LocationRemovedEventNode::~LocationRemovedEventNode()
	{
	}

	void LocationRemovedEventNode::OnInit()
	{
		EventNode::OnInit();

		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");

		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);
	}
	void LocationRemovedEventNode::OnEvent(const cardgame::Game::EventLocationRemoved& aData)
	{
		myLocationOut->SetDefaultValue(aData.Location);
	}
}