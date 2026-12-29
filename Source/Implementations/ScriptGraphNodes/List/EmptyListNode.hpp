#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class EmptyListNode : public scriptgraph::Node
	{
	public:
		EmptyListNode();
		~EmptyListNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue);

		scriptgraph::ValueInputPin<std::vector<_ValueTy>>* myListIn;

		scriptgraph::ValueOutputPin<bool>* myEmptyOut;
	};


	template<class _ValueTy>
	inline EmptyListNode<_ValueTy>::EmptyListNode() :
		myEmptyOut(nullptr)
	{
	}
	template<class _ValueTy>
	inline EmptyListNode<_ValueTy>::~EmptyListNode()
	{
	}

	template<class _ValueTy>
	inline void EmptyListNode<_ValueTy>::OnInit()
	{
		myListIn = AddPin<scriptgraph::ValueInputPin<std::vector<_ValueTy>>>("List");

		myEmptyOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Empty");

		myListIn->SetDefaultValue({});

		myEmptyOut->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool EmptyListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<bool>::EvaluationCallbackData& aData, bool* outValue)
	{
		EmptyListNode& node = *reinterpret_cast<EmptyListNode*>(aData.UserData);

		std::vector<_ValueTy> list;
		if (not node.myListIn->Evaluate(&list))
		{
			return false;
		}

		*outValue = list.empty();

		return true;
	}
}