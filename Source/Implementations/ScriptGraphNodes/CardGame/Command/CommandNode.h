#pragma once
#include "../CardGameNode.h"
#include "../../ExecutableNode.h"

namespace nodes
{
	class CommandNode : public CardGameNode, public ExecutableNode
	{
	protected:
		virtual void OnInit() override { ExecutableNode::OnInit(); };
	};
}