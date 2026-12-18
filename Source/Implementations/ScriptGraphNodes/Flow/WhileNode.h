#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class WhileNode : public scriptgraph::Node
	{
	public:
		WhileNode();
		~WhileNode();

	protected:
		void OnInit() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);
		static void Break(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::FlowInputPin* myFlowInput;
		scriptgraph::FlowInputPin* myBreakFlowInput;
		scriptgraph::ValueInputPin<bool>* myConditionInput;

		scriptgraph::FlowOutputPin* myLoopFlowOutput;
		scriptgraph::FlowOutputPin* myEndFlowOutput;

		bool myLooping;
	};
}