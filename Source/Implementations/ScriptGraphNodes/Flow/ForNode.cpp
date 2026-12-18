#include "ForNode.h"

namespace nodes
{
	ForNode::ForNode() :
		myFlowInput(nullptr),
		myBreakFlowInput(nullptr),
		myLoopFlowOutput(nullptr),
		myEndFlowOutput(nullptr),
		myCountInput(nullptr),
		myIndexOutput(nullptr),
		myLooping(false)
	{
	}
	ForNode::~ForNode()
	{
	}

	void ForNode::OnInit()
	{
		myFlowInput = AddPin<scriptgraph::FlowInputPin>("Start");
		myBreakFlowInput = AddPin<scriptgraph::FlowInputPin>("Break");
		myCountInput = AddPin<scriptgraph::ValueInputPin<int>>("Count");

		myLoopFlowOutput = AddPin<scriptgraph::FlowOutputPin>("Loop");
		myEndFlowOutput = AddPin<scriptgraph::FlowOutputPin>("End");
		myIndexOutput = AddPin<scriptgraph::ValueOutputPin<int>>("Index");

		myFlowInput->SetCallback(&Executor, this);
		myBreakFlowInput->SetCallback(&Break, this);
	}

	void ForNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		ForNode& node = *reinterpret_cast<ForNode*>(aData.UserData);

		node.myLooping = true;

		int count = 0;
		if (not node.myCountInput->Evaluate(&count))
		{
			return;
		}

		for (int i = 0; i < count; i++)
		{
			if (not node.myLooping)
			{
				break;
			}
			node.myIndexOutput->SetDefaultValue(i);
			node.myLoopFlowOutput->Invoke();
		}

		node.myEndFlowOutput->Invoke();
	}
	void ForNode::Break(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		ForNode& node = *reinterpret_cast<ForNode*>(aData.UserData);
		node.myLooping = false;
	}
}
