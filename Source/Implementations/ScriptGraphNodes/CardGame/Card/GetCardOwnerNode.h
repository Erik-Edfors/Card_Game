#pragma once
#include "../CardGameNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class GetCardOwnerNode : public CardGameNode
	{
	public:
		GetCardOwnerNode();
		~GetCardOwnerNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<cardgame::PlayerID>::EvaluationCallbackData& aData, cardgame::PlayerID* outValue);

		scriptgraph::ValueInputPin<cardgame::CardID>* myCardIn;
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}