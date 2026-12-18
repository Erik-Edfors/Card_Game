#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class NotNode : public scriptgraph::Node
	{
	public:
		NotNode();
		~NotNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue);

		scriptgraph::ValueInputPin<bool>* myInputPin;
	};

	inline NotNode::NotNode() : 
		myInputPin(nullptr)
	{
	}
	inline NotNode::~NotNode()
	{
	}
	inline void NotNode::OnInit()
	{
		myInputPin = AddPin<scriptgraph::ValueInputPin<bool>>("In");

		AddPin<scriptgraph::ValueOutputPin<bool>>("Out")->SetCallback(&Evaluator, this);
	}

	inline bool NotNode::Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue)
	{
		NotNode& node = *reinterpret_cast<NotNode*>(aData.UserData);

		return not node.myInputPin->Evaluate(outValue);
	}
}