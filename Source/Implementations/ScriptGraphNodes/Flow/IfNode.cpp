#include "IfNode.h"

namespace nodes
{
	IfNode::IfNode() : 
		myFlowInput(nullptr),
		myValueInput(nullptr),
		myFlowOutputTrue(nullptr),
		myFlowOutputFalse(nullptr)
	{
	}
	IfNode::~IfNode()
	{
	}
	void IfNode::OnInit()
	{
		myFlowInput = AddPin<scriptgraph::FlowInputPin>("In");
		myFlowInput->SetCallback(Executor, this);

		myValueInput = AddPin<scriptgraph::ValueInputPin<bool>>("Value");

		myFlowOutputTrue = AddPin<scriptgraph::FlowOutputPin>("True");
		myFlowOutputFalse = AddPin<scriptgraph::FlowOutputPin>("False");
	}

	void IfNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		IfNode& node = *reinterpret_cast<IfNode*>(aData.UserData);

		bool value;
		if (not node.myValueInput->Evaluate(&value))
		{
			//TODO: Log error.
			return;
		}

		if (value)
		{
			node.myFlowOutputTrue->Invoke();
		}
		else
		{
			node.myFlowOutputFalse->Invoke();
		}
	}
}