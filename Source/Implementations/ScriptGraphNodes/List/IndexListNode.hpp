#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class IndexListNode : public scriptgraph::Node
	{
	public:
		IndexListNode();
		~IndexListNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue);

		scriptgraph::ValueInputPin<std::vector<_ValueTy>>* myListIn;
		scriptgraph::ValueInputPin<int>* myIndexIn;

		scriptgraph::ValueOutputPin<_ValueTy>* myValueOut;
	};
	template<class _ValueTy>
	inline IndexListNode<_ValueTy>::IndexListNode() :
		myListIn(nullptr),
		myIndexIn(nullptr),
		myValueOut(nullptr)
	{
	}
	template<class _ValueTy>
	inline IndexListNode<_ValueTy>::~IndexListNode()
	{
	}

	template<class _ValueTy>
	inline void IndexListNode<_ValueTy>::OnInit()
	{
		myListIn = AddPin<scriptgraph::ValueInputPin<std::vector<_ValueTy>>>("List");
		myIndexIn = AddPin<scriptgraph::ValueInputPin<int>>("Index");

		myValueOut = AddPin<scriptgraph::ValueOutputPin<_ValueTy>>("Value");

		myListIn->SetDefaultValue({});
		myIndexIn->SetDefaultValue(0);

		myValueOut->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool IndexListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue)
	{
		IndexListNode& node = *reinterpret_cast<IndexListNode*>(aData.UserData);

		int index;
		if (not node.myIndexIn->Evaluate(&index))
		{
			return false;
		}

		if (index < 0)
		{
			//TODO: Log error.
			return false;
		}

		std::vector<_ValueTy> list;
		if (not node.myListIn->Evaluate(&list))
		{
			return false;
		}

		if (index >= list.size())
		{
			//TODO: log error.
			return false;
		}

		*outValue = std::move(list[index]);

		return true;
	}
}