#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _ValueTy>
	class NotEqualsNode : public scriptgraph::Node
	{
	public:
		NotEqualsNode();
		~NotEqualsNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myAPin;
		scriptgraph::ValueInputPin<_ValueTy>* myBPin;
	};

	template<class _ValueTy>
	inline NotEqualsNode<_ValueTy>::NotEqualsNode() :
		myAPin(nullptr),
		myBPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline NotEqualsNode<_ValueTy>::~NotEqualsNode()
	{
	}

	template<class _ValueTy>
	inline void NotEqualsNode<_ValueTy>::OnInit()
	{
		myAPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("A");
		myBPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<bool>>("Result")->SetCallback(&Evaluator, this);
	}
	template<class _ValueTy>
	inline bool NotEqualsNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue)
	{
		NotEqualsNode<_ValueTy>& node = *reinterpret_cast<NotEqualsNode<_ValueTy>*>(aData.UserData);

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

		*outValue = a != b;

		return true;
	}
}