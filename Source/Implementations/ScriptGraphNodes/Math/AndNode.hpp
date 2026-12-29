#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _LHSTy, class _RHSTy, class _ResTy>
	class AndNode : public scriptgraph::Node
	{
	public:
		AndNode();
		~AndNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ResTy>::EvaluationCallbackData& aData, _ResTy* outValue);

		scriptgraph::ValueInputPin<_LHSTy>* myLeftIn;
		scriptgraph::ValueInputPin<_RHSTy>* myRightIn;
	};

	template<class _LHSTy, class _RHSTy, class _ResTy>
	inline AndNode<_LHSTy, _RHSTy, _ResTy>::AndNode() :
		myLeftIn(nullptr),
		myRightIn(nullptr)
	{
	}
		template<class _LHSTy, class _RHSTy, class _ResTy>
	inline AndNode<_LHSTy, _RHSTy, _ResTy>::~AndNode()
	{
	}

		template<class _LHSTy, class _RHSTy, class _ResTy>
	inline void AndNode<_LHSTy, _RHSTy, _ResTy>::OnInit()
	{
		myLeftIn = AddPin<scriptgraph::ValueInputPin<_LHSTy>>("A");
		myRightIn = AddPin<scriptgraph::ValueInputPin<_RHSTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<_ResTy>>("Result")->SetCallback(&Evaluator, this);
	}
		template<class _LHSTy, class _RHSTy, class _ResTy>
	inline bool AndNode<_LHSTy, _RHSTy, _ResTy>::Evaluator(const scriptgraph::ValueOutputPin<_ResTy>::EvaluationCallbackData& aData, _ResTy* outValue)
	{
		AndNode<_LHSTy, _RHSTy, _ResTy>& node = *reinterpret_cast<AndNode<_LHSTy, _RHSTy, _ResTy>*>(aData.UserData);

		_LHSTy a = {};
		_RHSTy b = {};

		if (not node.myLeftIn->Evaluate(&a))
		{
			return false;
		}
		if (not node.myRightIn->Evaluate(&b))
		{
			return false;
		}

		*outValue = a && b;

		return true;
	}
}