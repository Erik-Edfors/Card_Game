#pragma once
#include "CommandNode.h"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
#include <Implementations/CardGame/Defines.h>

namespace nodes
{
	class RemovePlayerResourcesCommandNode : public CommandNode
	{
	public:
		RemovePlayerResourcesCommandNode();
		~RemovePlayerResourcesCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueInputPin<cardgame::CardID>* mySourceIn;
		scriptgraph::ValueInputPin<int>* myAmountIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}