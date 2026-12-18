#pragma once
#include "../CardGameNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardConstantNode : public CardGameNode
	{
	public:
		CardConstantNode();
		~CardConstantNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<cardgame::CardID>::EvaluationCallbackData& aData, cardgame::CardID* outValue);

		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
	};
}