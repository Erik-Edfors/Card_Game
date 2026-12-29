#pragma once
#include "CommandNode.h"

#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayCardCommandNode : public CommandNode
	{
	public:
		PlayCardCommandNode();
		~PlayCardCommandNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::ValueInputPin<cardgame::CardID>* myCardIn;
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueInputPin<bool>* myIgnoreCostIn;

		scriptgraph::ValueOutputPin<bool>* mySucceededOut;
	};
}