#pragma once
#include "CommandNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class GenerateUniformRandomIntegerCommandNode : public CommandNode
	{
	public:
		GenerateUniformRandomIntegerCommandNode();
		~GenerateUniformRandomIntegerCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		scriptgraph::ValueInputPin<int>* myMinIn;
		scriptgraph::ValueInputPin<int>* myMaxIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
		scriptgraph::ValueOutputPin<int>* myNumberOut;
	};
}