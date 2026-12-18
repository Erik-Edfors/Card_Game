#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _ValueTy>
	class MultiplicationNode : public scriptgraph::Node
	{
	public:
		MultiplicationNode();
		~MultiplicationNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myAPin;
		scriptgraph::ValueInputPin<_ValueTy>* myBPin;
	};

	template<class _ValueTy>
	inline MultiplicationNode<_ValueTy>::MultiplicationNode() :
		myAPin(nullptr),
		myBPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline MultiplicationNode<_ValueTy>::~MultiplicationNode()
	{
	}

	template<class _ValueTy>
	inline void MultiplicationNode<_ValueTy>::OnInit()
	{
		myAPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("A");
		myBPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<_ValueTy>>("Result")->SetCallback(&Evaluator, this);
	}
	template<class _ValueTy>
	inline bool MultiplicationNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue)
	{
		MultiplicationNode<_ValueTy>& node = *reinterpret_cast<MultiplicationNode<_ValueTy>*>(aData.UserData);

		_ValueTy a = {},
			b = {};

		if (not node.myAPin->Evaluate(&a))
		{
			return false;
		}
		if (not node.myBPin->Evaluate(&b))
		{
			return false;
		}

		*outValue = a + b;

		return true;
	}
}