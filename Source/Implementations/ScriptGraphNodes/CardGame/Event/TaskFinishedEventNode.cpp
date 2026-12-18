#include "TaskFinishedEventNode.h"

namespace nodes
{
	TaskFinishedEventNode::TaskFinishedEventNode()
	{
	}
	TaskFinishedEventNode::~TaskFinishedEventNode()
	{
	}

	void TaskFinishedEventNode::OnInit()
	{
		EventNode::OnInit();

		myTypeOut = AddPin<scriptgraph::ValueOutputPin<cardgame::TASK_TYPE>>("Type");
	}
	void TaskFinishedEventNode::OnEvent(const cardgame::Game::EventTaskFinished& aData)
	{
		myTypeOut->SetDefaultValue(aData.Type);
	}
}
