#pragma once
#include "../CardGameNode.h"
#include <Implementations/CardGame/Defines.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class GetPlayerDiscardNode : public CardGameNode
	{
	public:
		GetPlayerDiscardNode();
		~GetPlayerDiscardNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<cardgame::LocationID>::EvaluationCallbackData& aData, cardgame::LocationID* outValue);

		scriptgraph::ValueInputPin<cardgame::PlayerID>* myPlayerIn;

		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}