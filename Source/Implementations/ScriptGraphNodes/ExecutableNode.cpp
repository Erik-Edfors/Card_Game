#include "ExecutableNode.h"

namespace nodes
{
	ExecutableNode::ExecutableNode() : 
		myFlowIn(nullptr),
		myFlowOut(nullptr)
	{
	}
	ExecutableNode::~ExecutableNode()
	{
	}

	void ExecutableNode::OnInit()
	{
		myFlowIn = AddPin<scriptgraph::FlowInputPin>("In");
		myFlowOut = AddPin<scriptgraph::FlowOutputPin>("Out");

		myFlowIn->SetCallback(&Executor, this);
	}

	void ExecutableNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		ExecutableNode& node = *reinterpret_cast<ExecutableNode*>(aData.UserData);

		node.OnExec();
		node.myFlowOut->Invoke();
	}
}
