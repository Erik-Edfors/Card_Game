#pragma once
#include "../CardGameNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class IsCardInHandNode : public CardGameNode
	{
	public:
		IsCardInHandNode();
		~IsCardInHandNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue);

		scriptgraph::ValueInputPin<cardgame::CardID>* myCardIn;
		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;
		scriptgraph::ValueOutputPin<bool>* myResultOut;
	};
}