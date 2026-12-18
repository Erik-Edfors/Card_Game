#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>

namespace nodes
{
	class IfNode : public scriptgraph::Node
	{
	public:
		IfNode();
		~IfNode();

	protected:
		void OnInit() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::FlowInputPin* myFlowInput;
		scriptgraph::ValueInputPin<bool>* myValueInput;

		scriptgraph::FlowOutputPin* myFlowOutputTrue;
		scriptgraph::FlowOutputPin* myFlowOutputFalse;
	};
}