#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CreatePlayerCommandNode : public CommandNode
	{
	public:
		CreatePlayerCommandNode();
		~CreatePlayerCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}