#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _ValueTy>
	class LessThanNode : public scriptgraph::Node
	{
	public:
		LessThanNode();
		~LessThanNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myAPin;
		scriptgraph::ValueInputPin<_ValueTy>* myBPin;
	};

	template<class _ValueTy>
	inline LessThanNode<_ValueTy>::LessThanNode() :
		myAPin(nullptr),
		myBPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline LessThanNode<_ValueTy>::~LessThanNode()
	{
	}

	template<class _ValueTy>
	inline void LessThanNode<_ValueTy>::OnInit()
	{
		myAPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("A");
		myBPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<bool>>("Result")->SetCallback(&Evaluator, this);
	}
	template<class _ValueTy>
	inline bool LessThanNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue)
	{
		LessThanNode<_ValueTy>& node = *reinterpret_cast<LessThanNode<_ValueTy>*>(aData.UserData);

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

		*outValue = a < b;

		return true;
	}
}