#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class LocationCreatedEventNode : public EventNode<cardgame::Game::EVENT_LOCATION_CREATED, cardgame::Game::EventLocationCreated>
	{
	public:
		LocationCreatedEventNode();
		~LocationCreatedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventLocationCreated& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}