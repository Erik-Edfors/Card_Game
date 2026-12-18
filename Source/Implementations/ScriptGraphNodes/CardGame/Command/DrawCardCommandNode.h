#pragma once
#include "CommandNode.h"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
#include <Implementations/CardGame/Defines.h>

namespace nodes
{
	class DrawCardCommandNode : public CommandNode
	{
	public:
		DrawCardCommandNode();
		~DrawCardCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}