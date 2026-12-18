#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
//#include <Implementations/CardGame/Defines.h>

namespace nodes
{
	class TaskFinishedEventNode : public EventNode<cardgame::Game::EVENT_TASK_FINISHED, cardgame::Game::EventTaskFinished>
	{
	public:
		TaskFinishedEventNode();
		~TaskFinishedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventTaskFinished& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::TASK_TYPE>* myTypeOut;
	};
}