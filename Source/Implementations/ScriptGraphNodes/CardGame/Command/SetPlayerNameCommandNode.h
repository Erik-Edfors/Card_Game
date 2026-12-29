#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class SetPlayerNameCommandNode : public CommandNode
	{
	public:
		SetPlayerNameCommandNode();
		~SetPlayerNameCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueInputPin<std::string>* myNameIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}