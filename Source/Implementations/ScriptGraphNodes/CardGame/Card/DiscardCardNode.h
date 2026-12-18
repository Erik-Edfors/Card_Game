#pragma once
#include "../CardGameNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class DiscardCardNode : public CardGameNode
	{
	public:
		DiscardCardNode();
		~DiscardCardNode();

	protected:
		void OnInit() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::FlowInputPin* myFlowIn;
		scriptgraph::ValueInputPin<cardgame::CardID>* myCardIn;

		scriptgraph::FlowOutputPin* myFlowOut;
		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}