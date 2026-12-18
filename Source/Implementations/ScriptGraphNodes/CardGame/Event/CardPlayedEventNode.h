#pragma once
#include <Core/ScriptGraph/ScriptGraph.h>
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <Implementations/CardGame/Game.h>

namespace nodes
{
	class CardPlayedEventNode : public scriptgraph::Node
	{
	public:
		CardPlayedEventNode();
		~CardPlayedEventNode();

	protected:
		void OnInit() override;

	private:
		static void OnEvent(const scriptgraph::ScriptGraph::EventCallbackData& aData);

		scriptgraph::FlowOutputPin* myFlowOut;

		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<int>* myPayedOut;

		scriptgraph::ScriptGraph::CallbackId myCallbackId;
	};
}