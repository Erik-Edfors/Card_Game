#pragma once
#include "../CardGameNode.h"

#include <Implementations/CardGame/Defines.h>

#include <Core/ScriptGraph/ScriptGraph.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace shared
{
	class TargetPlayCardsTask;
}

namespace nodes
{
	class SelectCardsTaskNode : public CardGameNode
	{
	public:
		SelectCardsTaskNode();
		~SelectCardsTaskNode();

	protected:
		void OnInit() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		static void OnTaskFinished(const scriptgraph::ScriptGraph::EventCallbackData& aData);

		scriptgraph::ScriptGraph::CallbackId myEventId;

		std::unique_ptr<shared::TargetPlayCardsTask> myTask;

		scriptgraph::FlowInputPin* myFlowIn;
		scriptgraph::FlowOutputPin* myFlowOut;
		scriptgraph::FlowOutputPin* myTaskFinishedOut;

		//scriptgraph::ValueInputPin<int> myMinIn;
		//scriptgraph::ValueInputPin<int> myMaxIn;
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueInputPin<std::string>* myPromptIn;

		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
	};
}