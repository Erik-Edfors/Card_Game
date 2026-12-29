#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class RemoveLocationCommandNode : public CommandNode
	{
	public:
		RemoveLocationCommandNode();
		~RemoveLocationCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<cardgame::LocationID>* myLocationIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}