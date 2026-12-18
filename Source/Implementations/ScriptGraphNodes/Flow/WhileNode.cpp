#include "WhileNode.h"

namespace nodes
{
	WhileNode::WhileNode() :
		myFlowInput(nullptr),
		myBreakFlowInput(nullptr),
		myConditionInput(nullptr),
		myLoopFlowOutput(nullptr),
		myEndFlowOutput(nullptr),
		myLooping(nullptr)
	{
	}
	WhileNode::~WhileNode()
	{
	}

	void WhileNode::OnInit()
	{
		myFlowInput = AddPin<scriptgraph::FlowInputPin>("Start");
		myBreakFlowInput = AddPin<scriptgraph::FlowInputPin>("Break");
		myConditionInput = AddPin<scriptgraph::ValueInputPin<bool>>("Condition");

		myLoopFlowOutput = AddPin<scriptgraph::FlowOutputPin>("Loop");
		myEndFlowOutput = AddPin<scriptgraph::FlowOutputPin>("End");

		myFlowInput->SetCallback(&Executor, this);
		myBreakFlowInput->SetCallback(&Break, this);
	}

	void WhileNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		WhileNode& node = *reinterpret_cast<WhileNode*>(aData.UserData);

		if (not node.myConditionInput->Evaluate(&node.myLooping))
		{
			node.myLooping = false;
			return;
		}

		while (node.myLooping)
		{
			node.myLoopFlowOutput->Invoke();

			if (node.myLooping)
			{
				if (not node.myConditionInput->Evaluate(&node.myLooping))
				{
					node.myLooping = false;
					return;
				}
			}
		}
		node.myEndFlowOutput->Invoke();

		node.myLooping = false;
	}
	void WhileNode::Break(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		WhileNode& node = *reinterpret_cast<WhileNode*>(aData.UserData);
		node.myLooping = false;
	}
}
