#include "PrintNode.hpp"
#include <Core/Logger/Logger.h>

namespace nodes
{
	PrintNode::PrintNode() :
		myInput(nullptr)
	{
	}
	PrintNode::~PrintNode()
	{
	}
	void PrintNode::OnInit()
	{
		ExecutableNode::OnInit(),

		myInput = AddPin<scriptgraph::ValueInputPin<std::string>>("Text");
	}
	void PrintNode::OnExec()
	{
		std::string value;
		if (myInput->Evaluate(&value))
		{
			LOG_INFO("ScriptGraph/PrintNode", value);
		}
	}
}
