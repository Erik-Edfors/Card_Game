#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <cmath>

namespace nodes
{
	template<class _ValueTy>
	class ModulusNodeFloat : public scriptgraph::Node
	{
	public:
		ModulusNodeFloat();
		~ModulusNodeFloat();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myAPin;
		scriptgraph::ValueInputPin<_ValueTy>* myBPin;
	};

	template<class _ValueTy>
	inline ModulusNodeFloat<_ValueTy>::ModulusNodeFloat() :
		myAPin(nullptr),
		myBPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline ModulusNodeFloat<_ValueTy>::~ModulusNodeFloat()
	{
	}

	template<class _ValueTy>
	inline void ModulusNodeFloat<_ValueTy>::OnInit()
	{
		myAPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("A");
		myBPin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("B");

		AddPin<scriptgraph::ValueOutputPin<_ValueTy>>("Result")->SetCallback(&Evaluator, this);
	}
	template<class _ValueTy>
	inline bool ModulusNodeFloat<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<_ValueTy>::EvaluationCallbackData& aData, _ValueTy* outValue)
	{
		ModulusNodeFloat& node = *reinterpret_cast<ModulusNodeFloat*>(aData.UserData);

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

		*outValue = std::fmod(a, b);

		return true;
	}
}