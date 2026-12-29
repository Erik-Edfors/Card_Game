#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class PushListNode : public scriptgraph::Node
	{
	public:
		PushListNode();
		~PushListNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue);

		scriptgraph::ValueInputPin<std::vector<_ValueTy>>* myListIn;
		scriptgraph::ValueInputPin<_ValueTy>* myValueIn;

		scriptgraph::ValueOutputPin<std::vector<_ValueTy>>* myListOut;
	};
	template<class _ValueTy>
	inline PushListNode<_ValueTy>::PushListNode() :
		myListIn(nullptr),
		myValueIn(nullptr),
		myListOut(nullptr)
	{
	}
	template<class _ValueTy>
	inline PushListNode<_ValueTy>::~PushListNode()
	{
	}

	template<class _ValueTy>
	inline void PushListNode<_ValueTy>::OnInit()
	{
		myListIn = AddPin<scriptgraph::ValueInputPin<std::vector<_ValueTy>>>("List");
		myValueIn = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("Value");

		myListOut = AddPin<scriptgraph::ValueOutputPin<std::vector<_ValueTy>>>("Out");

		myListIn->SetDefaultValue({});
		myValueIn->SetDefaultValue({});

		myListOut->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool PushListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue)
	{
		PushListNode& node = *reinterpret_cast<PushListNode*>(aData.UserData);

		_ValueTy value;
		if (not node.myValueIn->Evaluate(&value))
		{
			return false;
		}

		std::vector<_ValueTy> list;
		if (not node.myListIn->Evaluate(&list))
		{
			return false;
		}

		list.push_back(std::move(value));

		*outValue = std::move(list);

		return true;
	}
}