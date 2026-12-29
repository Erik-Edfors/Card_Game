#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <vector>

namespace nodes
{
	template<class _ValueTy>
	class ConstructListNode : public scriptgraph::Node
	{
	public:
		ConstructListNode();
		~ConstructListNode();

		bool AddInput();
		bool RemoveInput();

	protected:
		void OnInit() override;
		void OnSerialize(CommonUtilities::Writer& aWriter, scriptgraph::Context* aContext) override;
		void OnDeserialize(CommonUtilities::Reader& aReader, scriptgraph::Context* aContext) override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue);

		std::vector<scriptgraph::ValueInputPin<_ValueTy>*> myInputPins;

		scriptgraph::ValueOutputPin<std::vector<_ValueTy>>* myListOutPin;
	};


	template<class _ValueTy>
	inline ConstructListNode<_ValueTy>::ConstructListNode() :
		myListOutPin(nullptr)
	{
	}
	template<class _ValueTy>
	inline ConstructListNode<_ValueTy>::~ConstructListNode()
	{
	}

	template<class _ValueTy>
	inline bool ConstructListNode<_ValueTy>::AddInput()
	{
		const size_t index = myInputPins.size();
		scriptgraph::ValueInputPin<_ValueTy>* pin = AddPin<scriptgraph::ValueInputPin<_ValueTy>>(std::to_string(index));

		if (pin == nullptr)
		{
			return false;
		}

		myInputPins.push_back(pin);
		return true;
	}
	template<class _ValueTy>
	inline bool ConstructListNode<_ValueTy>::RemoveInput()
	{
		if (not myInputPins.empty())
		{
			if (RemovePin(myInputPins.back()))
			{
				myInputPins.pop_back();
				return true;
			}
		}
		return false;
	}

	template<class _ValueTy>
	inline void ConstructListNode<_ValueTy>::OnInit()
	{
		myListOutPin = AddPin<scriptgraph::ValueOutputPin<std::vector<_ValueTy>>>("List");

		myListOutPin->SetCallback(&Evaluator, this);
	}

	template<class _ValueTy>
	inline void ConstructListNode<_ValueTy>::OnSerialize(CommonUtilities::Writer& aWriter, scriptgraph::Context* aContext)
	{
		aContext;

		size_t numArgPins = myInputPins.size();

		CommonUtilities::Serializer serializer;
		if (not serializer.Write(numArgPins, aWriter))
		{
			//TODO: Log error.
		}
	}
	template<class _ValueTy>
	inline void ConstructListNode<_ValueTy>::OnDeserialize(CommonUtilities::Reader& aReader, scriptgraph::Context* aContext)
	{
		aContext;

		size_t numArgPins = 0;
		CommonUtilities::Serializer serializer;
		if (not serializer.Read(numArgPins, aReader, sizeof(numArgPins)))
		{
			//TODO: Log error.
		}

		for (size_t i = 0; i < numArgPins; i++)
		{
			AddInput();
		}
	}

	template<class _ValueTy>
	inline bool ConstructListNode<_ValueTy>::Evaluator(const scriptgraph::ValueOutputPin<std::vector<_ValueTy>>::EvaluationCallbackData& aData, std::vector<_ValueTy>* outValue)
	{
		ConstructListNode& node = *reinterpret_cast<ConstructListNode*>(aData.UserData);

		std::vector<_ValueTy> result = {};
		result.resize(node.myInputPins.size());

		for (size_t i = 0; i < node.myInputPins.size(); i++)
		{
			_ValueTy value;
			if (not node.myInputPins[i]->Evaluate(&value))
			{
				return false;
			}
			result[i] = std::move(value);
		}

		*outValue = std::move(result);

		return true;
	}
}