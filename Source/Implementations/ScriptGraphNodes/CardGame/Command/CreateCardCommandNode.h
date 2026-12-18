#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CreateCardCommandNode : public CommandNode
	{
	public:
		CreateCardCommandNode();
		~CreateCardCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<std::string>* myResourceIn;
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueInputPin<cardgame::LocationID>* myLocationIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}