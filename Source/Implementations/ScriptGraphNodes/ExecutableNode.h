#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>

namespace nodes
{
	class ExecutableNode : public virtual scriptgraph::Node
	{
	public:
		ExecutableNode();
		virtual ~ExecutableNode();

	protected:
		virtual void OnInit() override;
		virtual void OnExec() = 0;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::FlowInputPin* myFlowIn;
		scriptgraph::FlowOutputPin* myFlowOut;
	};
}