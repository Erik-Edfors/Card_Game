#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class SizeListNode : public scriptgraph::Node
	{
	public:
		SizeListNode();
		~SizeListNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<int>::EvaluationCallbackData& aData, int* outValue);

		scriptgraph::ValueInputPin<std::vector<_ValueTy>>* myListIn;

		scriptgraph::ValueOutputPin<int>* mySizeOut;
	};


	template<class _ValueTy>
	inline SizeListNode<_ValueTy>::SizeListNode() : 
		mySizeOut(nullptr)
	{
	}
	template<class _ValueTy>
	inline SizeListNode<_ValueTy>::~SizeListNode()
	{
	}

	template<class _ValueTy>
	inline void SizeListNode<_ValueTy>::OnInit()
	{
		myListIn = AddPin<scriptgraph::ValueInputPin<std::vector<_ValueTy>>>("List");

		mySizeOut = AddPin<scriptgraph::ValueOutputPin<int>>("Size");

		myListIn->SetDefaultValue({});

		mySizeOut->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool SizeListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<int>::EvaluationCallbackData& aData, int* outValue)
	{
		SizeListNode& node = *reinterpret_cast<SizeListNode*>(aData.UserData);

		std::vector<_ValueTy> list;
		if (not node.myListIn->Evaluate(&list))
		{
			return false;
		}

		*outValue = static_cast<int>(list.size());

		return true;
	}
}