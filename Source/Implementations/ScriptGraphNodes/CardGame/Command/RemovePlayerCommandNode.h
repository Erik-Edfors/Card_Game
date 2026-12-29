#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class RemovePlayerCommandNode : public CommandNode
	{
	public:
		RemovePlayerCommandNode();
		~RemovePlayerCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}