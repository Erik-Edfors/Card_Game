#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class PopListNode : public scriptgraph::Node
	{
	public:
		PopListNode();
		~PopListNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue);

		scriptgraph::ValueInputPin<std::vector<_ValueTy>>* myListIn;

		scriptgraph::ValueOutputPin<std::vector<_ValueTy>>* myListOut;
	};
	template<class _ValueTy>
	inline PopListNode<_ValueTy>::PopListNode() :
		myListIn(nullptr),
		myListOut(nullptr)
	{
	}
	template<class _ValueTy>
	inline PopListNode<_ValueTy>::~PopListNode()
	{
	}

	template<class _ValueTy>
	inline void PopListNode<_ValueTy>::OnInit()
	{
		myListIn = AddPin<scriptgraph::ValueInputPin<std::vector<_ValueTy>>>("List");

		myListOut = AddPin<scriptgraph::ValueOutputPin<std::vector<_ValueTy>>>("Out");

		myListIn->SetDefaultValue({});

		myListOut->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool PopListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue)
	{
		PopListNode& node = *reinterpret_cast<PopListNode*>(aData.UserData);

		std::vector<_ValueTy> list;
		if (not node.myListIn->Evaluate(&list))
		{
			return false;
		}

		if (not list.empty())
		{
			list.pop_back();
		}

		*outValue = std::move(list);

		return true;
	}
}