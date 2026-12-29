#pragma once
#include "CommandNode.h"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
#include <Implementations/CardGame/Defines.h>

namespace nodes
{
	class EndTurnCommandNode : public CommandNode
	{
	public:
		EndTurnCommandNode();
		~EndTurnCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}