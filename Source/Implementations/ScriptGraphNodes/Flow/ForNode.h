#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class ForNode : public scriptgraph::Node
	{
	public:
		ForNode();
		~ForNode();

	protected:
		void OnInit() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);
		static void Break(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::FlowInputPin* myFlowInput;
		scriptgraph::FlowInputPin* myBreakFlowInput;
		scriptgraph::FlowOutputPin* myLoopFlowOutput;
		scriptgraph::FlowOutputPin* myEndFlowOutput;

		scriptgraph::ValueInputPin<int>* myCountInput;
		scriptgraph::ValueOutputPin<int>* myIndexOutput;

		bool myLooping;
	};
}