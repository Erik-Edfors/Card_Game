#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>
#include <Core/CommonUtilities/Serialization/Serializer.hpp>
#include <Core/CommonUtilities/Serialization/MemoryWrapper.hpp>

#include <format>

namespace nodes
{
	template<class _ValueTy>
	class ConstantNode : public scriptgraph::Node
	{
	public:
		ConstantNode();
		~ConstantNode();

		void SetValue(const _ValueTy& aValue);
		void SetValue(_ValueTy&& aValue);
		const _ValueTy& GetValue() const;

	protected:
		void OnInit() override;

	private:
		scriptgraph::ValueOutputPin<_ValueTy>* myValueOutput;
	};

	template<class _ValueTy>
	inline ConstantNode<_ValueTy>::ConstantNode() : 
		myValueOutput(nullptr)
	{
	}
	template<class _ValueTy>
	inline ConstantNode<_ValueTy>::~ConstantNode()
	{
	}

	template<class _ValueTy>
	inline void ConstantNode<_ValueTy>::SetValue(const _ValueTy& aValue)
	{
		// Pins handle their own serialization, so no need to add serialization logic for this.
		myValueOutput->SetDefaultValue(aValue);
	}
	template<class _ValueTy>
	inline void ConstantNode<_ValueTy>::SetValue(_ValueTy&& aValue)
	{
		// Pins handle their own serialization, so no need to add serialization logic for this.
		myValueOutput->SetDefaultValue(std::move(aValue));
	}
	template<class _ValueTy>
	inline const _ValueTy& ConstantNode<_ValueTy>::GetValue() const
	{
		return myValueOutput->GetDefaultValue();
	}

	template<class _ValueTy>
	inline void ConstantNode<_ValueTy>::OnInit()
	{
		myValueOutput = AddPin<scriptgraph::ValueOutputPin<_ValueTy>>("Value");
	}
}