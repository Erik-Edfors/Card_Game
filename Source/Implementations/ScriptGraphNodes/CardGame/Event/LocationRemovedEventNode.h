#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class LocationRemovedEventNode : public EventNode<cardgame::Game::EVENT_LOCATION_REMOVED, cardgame::Game::EventLocationRemoved>
	{
	public:
		LocationRemovedEventNode();
		~LocationRemovedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventLocationRemoved& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}