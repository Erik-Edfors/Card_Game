#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	template<class _ValueTy>
	class ToStringNode : public scriptgraph::Node
	{
	public:
		ToStringNode();
		~ToStringNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<std::string>::EvaluationCallbackData& aData, std::string* outValue);

		scriptgraph::ValueInputPin<_ValueTy>* myInput;
		scriptgraph::ValueOutputPin<std::string>* myOutput;
	};

	template<class _ValueTy>
	inline ToStringNode<_ValueTy>::ToStringNode() : 
		myInput(nullptr),
		myOutput(nullptr)
	{
	}

	template<class _ValueTy>
	inline ToStringNode<_ValueTy>::~ToStringNode()
	{
	}

	template<class _ValueTy>
	inline void ToStringNode<_ValueTy>::OnInit()
	{
		myInput = AddPin<scriptgraph::ValueInputPin<_ValueTy>>("In");
		myOutput = AddPin<scriptgraph::ValueOutputPin<std::string>>("Out");

		myOutput->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline bool ToStringNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<std::string>::EvaluationCallbackData& aData, std::string* outValue)
	{
		ToStringNode<_ValueTy>& node = *reinterpret_cast<ToStringNode<_ValueTy>*>(aData.UserData);

		_ValueTy value = {};
		if (not node.myInput->Evaluate(&value))
		{
			return false;
		}

		*outValue = std::to_string(value);

		return true;
	}
}