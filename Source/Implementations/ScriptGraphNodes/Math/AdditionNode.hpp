#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _ValueTy>
	class AdditionNode : public scriptgraph::Node
	{
	public:
		AdditionNode();
		~AdditionNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myAPin;
		scriptgraph::ValueInputPin<_ValueTy>* myBPin;
	};

	template<class _ValueTy>
	inline AdditionNode<_ValueTy>::AdditionNode() : 
		myAPin(nullptr),
		myBPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline AdditionNode<_ValueTy>::~AdditionNode()
	{
	}

	template<class _ValueTy>
	inline void AdditionNode<_ValueTy>::OnInit()
	{
		myAPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("A");
		myBPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<_ValueTy>>("Result")->SetCallback(&Evaluator, this);
	}
	template<class _ValueTy>
	inline bool AdditionNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue)
	{
		AdditionNode<_ValueTy>& node = *reinterpret_cast<AdditionNode<_ValueTy>*>(aData.UserData);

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