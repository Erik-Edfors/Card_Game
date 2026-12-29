#pragma once
#include "Pin.h"
#include <string>
#include <Core/CommonUtilities/Serialization/Serializer.hpp>
#include <Core/CommonUtilities/Something.hpp>

namespace scriptgraph
{
	template<class _Ty>
	class ValueOutputPin;

	template<class _Ty>
	class ValueInputPin : public Pin
	{
	public:
		ValueInputPin() noexcept;
		~ValueInputPin() noexcept;

		void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const override;
		void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

		PIN_KIND GetKind() const override;

		bool IsLinked(const Pin* aPin) const override;
		bool IsLinked() const override;
		bool CanLink(const Pin* aPin) const override;
		bool Link(Pin* aPin) override;
		bool Unlink(Pin* aPin) override;
		size_t Unlink() override;

		void SetDefaultValue(const _Ty& aValue);
		void SetDefaultValue(_Ty&& aValue);
		const _Ty& GetDefaultValue() const noexcept;

		bool Evaluate(_Ty* outValue) const;

	private:
		ValueOutputPin<_Ty>* myLinkedPin;
		_Ty myDefaultValue;
	};

	//class SomethingOutputPin
	//{
	//public:
	//	bool Evaluate(CommonUtilities::Something* outValue) const;
	//};

	template<class _Ty>
	class ValueOutputPin : public Pin
	{
	public:
		struct EvaluationCallbackData
		{
			void* UserData;
		};
		using EvaluationCallback = bool(*)(const EvaluationCallbackData& aData, _Ty* outValue);

		ValueOutputPin() noexcept;
		~ValueOutputPin() noexcept;

		void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const override;
		void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

		PIN_KIND GetKind() const override;

		bool IsLinked(const Pin* aPin) const override;
		bool IsLinked() const override;
		bool CanLink(const Pin* aPin) const override;
		bool Link(Pin* aPin) override;
		bool Unlink(Pin* aPin) override;
		size_t Unlink() override;

		void SetCallback(EvaluationCallback aCallback, void* aUserData);

		void SetDefaultValue(const _Ty& aValue);
		void SetDefaultValue(_Ty&& aValue);
		const _Ty& GetDefaultValue() const noexcept;

		bool Evaluate(_Ty* outValue) const;
		//bool Evaluate(CommonUtilities::Something* outValue) const override;

	private:
		std::vector<ValueInputPin<_Ty>*> myLinkedPins;

		_Ty myValue;

		EvaluationCallback myEvaluationCallback;
		EvaluationCallbackData myEvaluationCallbackData;
	};

	//class AnyValueInputPin : public Pin
	//{
	//public:
	//	AnyValueInputPin(std::string_view aName) noexcept;
	//	~AnyValueInputPin() noexcept;

	//	void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const override;
	//	void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

	//	PinType GetType() const override;
	//	PIN_KIND GetKind() const override;

	//	bool IsLinked(const Pin* aPin) const override;
	//	bool CanLink(const Pin* aPin) const override;
	//	bool Link(Pin* aPin) override;
	//	bool Unlink(const Pin* aPin) override;
	//	size_t Unlink() override;

	//	template<class _Ty>
	//	bool TryEvaluate(_Ty* outValue) const;

	//private:
	//	Pin* myLinkedPin;
	//	CommonUtilities::Something myValue;
	//};



	template<class _Ty>
	inline ValueInputPin<_Ty>::ValueInputPin() noexcept :
		myLinkedPin(nullptr)
	{
		myDefaultValue = {};
	}
	template<class _Ty>
	inline ValueInputPin<_Ty>::~ValueInputPin() noexcept
	{
		Unlink();
	}

	template<class _Ty>
	inline void ValueInputPin<_Ty>::Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const
	{
		aContext;

		CommonUtilities::Serializer serializer;
		serializer.Write(myDefaultValue, aWriter);
	}
	template<class _Ty>
	inline void ValueInputPin<_Ty>::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		constexpr size_t allocationLimit = 10'240;	// 10KB
		aContext;

		CommonUtilities::Serializer serializer;
		serializer.Read(myDefaultValue, aReader, allocationLimit);
	}

	template<class _Ty>
	inline PIN_KIND ValueInputPin<_Ty>::GetKind() const
	{
		return PIN_KIND_INPUT;
	}

	template<class _Ty>
	inline bool ValueInputPin<_Ty>::IsLinked(const Pin* aPin) const
	{
		return myLinkedPin != nullptr && myLinkedPin == aPin;
	}
	template<class _Ty>
	inline bool ValueInputPin<_Ty>::IsLinked() const
	{
		return myLinkedPin != nullptr;
	}
	template<class _Ty>
	inline bool ValueInputPin<_Ty>::CanLink(const Pin* aPin) const
	{
		return myLinkedPin == nullptr && dynamic_cast<const ValueOutputPin<_Ty>*>(aPin) != nullptr;
	}
	template<class _Ty>
	inline bool ValueInputPin<_Ty>::Link(Pin* aPin)
	{
		if (not CanLink(aPin) || not aPin->IsLinked(this) && not aPin->CanLink(this))
		{
			return false;
		}
		myLinkedPin = static_cast<ValueOutputPin<_Ty>*>(aPin);
		if (not aPin->IsLinked(this))
		{
			aPin->Link(this);
		}
		return true;
	}
	template<class _Ty>
	inline bool ValueInputPin<_Ty>::Unlink(Pin* aPin)
	{
		if (myLinkedPin == aPin)
		{
			myLinkedPin = nullptr;
			if (aPin->IsLinked(this))
			{
				if (not aPin->Unlink(this))
				{
					throw std::exception("Tried to unlink broken link!");
				}
			}
			return true;
		}
		return false;
	}
	template<class _Ty>
	inline size_t ValueInputPin<_Ty>::Unlink()
	{
		if (myLinkedPin != nullptr)
		{
			scriptgraph::Pin* linkedPin = myLinkedPin;
			myLinkedPin = nullptr;

			if (linkedPin->IsLinked(this))
			{
				if (not linkedPin->Unlink(this))
				{
					throw std::exception("Tried to unlink broken link!");
				}
			}
			return 1;
		}
		return 0;
	}

	template<class _Ty>
	inline void ValueInputPin<_Ty>::SetDefaultValue(const _Ty& aValue)
	{
		myDefaultValue = aValue;
	}
	template<class _Ty>
	inline void ValueInputPin<_Ty>::SetDefaultValue(_Ty&& aValue)
	{
		myDefaultValue = std::move(aValue);
	}
	template<class _Ty>
	inline const _Ty& ValueInputPin<_Ty>::GetDefaultValue() const noexcept
	{
		return myDefaultValue;
	}

	template<class _Ty>
	inline bool ValueInputPin<_Ty>::Evaluate(_Ty* outValue) const
	{
		if (myLinkedPin != nullptr)
		{
			StackContext context = {
				.InputPin = this,
				.OutputPin = myLinkedPin
			};
			PushStack(context);
			const bool result = myLinkedPin->Evaluate(outValue);
			PopStack();

			return result;
		}
		else
		{
			*outValue = myDefaultValue;
			return true;
		}
	}



	template<class _Ty>
	inline ValueOutputPin<_Ty>::ValueOutputPin() noexcept :
		myEvaluationCallback(nullptr),
		myEvaluationCallbackData({ .UserData = nullptr })
	{
	}
	template<class _Ty>
	inline ValueOutputPin<_Ty>::~ValueOutputPin() noexcept
	{
		Unlink();
	}

	template<class _Ty>
	inline void ValueOutputPin<_Ty>::Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const
	{
		aContext;

		CommonUtilities::Serializer serializer;
		serializer.Write(myValue, aWriter);
	}
	template<class _Ty>
	inline void ValueOutputPin<_Ty>::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		aContext;

		CommonUtilities::Serializer serializer;
		serializer.Read(myValue, aReader, 1'048'576);	// 1MB allocation limit.
	}

	template<class _Ty>
	inline PIN_KIND ValueOutputPin<_Ty>::GetKind() const
	{
		return PIN_KIND_OUTPUT;
	}

	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::IsLinked(const Pin* aPin) const
	{
		for (const ValueInputPin<_Ty>* pin : myLinkedPins)
		{
			if (pin == aPin)
			{
				return true;
			}
		}
		return false;
	}
	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::IsLinked() const
	{
		return not myLinkedPins.empty();
	}
	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::CanLink(const Pin* aPin) const
	{
		if (dynamic_cast<const ValueInputPin<_Ty>*>(aPin) == nullptr)
		{
			return false;
		}
		for (const ValueInputPin<_Ty>* pin : myLinkedPins)
		{
			if (pin == aPin)
			{
				return false;
			}
		}
		return true;
	}
	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::Link(Pin* aPin)
	{
		if (not CanLink(aPin) || not aPin->IsLinked(this) && not aPin->CanLink(this))
		{
			return false;
		}
		myLinkedPins.push_back(static_cast<ValueInputPin<_Ty>*>(aPin));
		if (not aPin->IsLinked(this))
		{
			aPin->Link(this);
		}
		return true;
	}
	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::Unlink(Pin* aPin)
	{
		ValueInputPin<_Ty>* pin = dynamic_cast<ValueInputPin<_Ty>*>(aPin);
		if (std::erase(myLinkedPins, pin) != 0)
		{
			if (aPin->IsLinked(this))
			{
				if (not aPin->Unlink(this))
				{
					throw std::exception("Tried to unlink broken link!");
				}
			}
			return true;
		}
		return false;
	}
	template<class _Ty>
	inline size_t ValueOutputPin<_Ty>::Unlink()
	{
		size_t count = myLinkedPins.size();
		std::vector<ValueInputPin<_Ty>*> linkedPins = std::move(myLinkedPins);
		myLinkedPins = {};

		for (ValueInputPin<_Ty>* pin : linkedPins)
		{
			if (pin->IsLinked(this))
			{
				if (not pin->Unlink(this))
				{
					throw std::exception("Tried to unlink broken link!");
				}
			}
		}

		linkedPins.clear();
		myLinkedPins = std::move(linkedPins);
		return count;
	}

	template<class _Ty>
	inline void ValueOutputPin<_Ty>::SetCallback(EvaluationCallback aCallback, void* aUserData)
	{
		myEvaluationCallback = aCallback;
		myEvaluationCallbackData = EvaluationCallbackData{
			.UserData = aUserData
		};
	}

	template<class _Ty>
	inline void ValueOutputPin<_Ty>::SetDefaultValue(const _Ty& aValue)
	{
		myValue = aValue;
	}
	template<class _Ty>
	inline void ValueOutputPin<_Ty>::SetDefaultValue(_Ty&& aValue)
	{
		myValue = std::move(aValue);
	}
	template<class _Ty>
	const _Ty& ValueOutputPin<_Ty>::GetDefaultValue() const noexcept
	{
		return myValue;
	}

	template<class _Ty>
	inline bool ValueOutputPin<_Ty>::Evaluate(_Ty* outValue) const
	{
		if (myEvaluationCallback != nullptr)
		{
			if (myEvaluationCallback(myEvaluationCallbackData, outValue))
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		*outValue = myValue;
		return true;
	}

	//template<class _Ty>
	//inline bool ValueOutputPin<_Ty>::Evaluate(CommonUtilities::Something* outValue) const
	//{
	//	if (myEvaluationCallback != nullptr)
	//	{
	//		if (myEvaluationCallback(myEvaluationCallbackData, outValue))
	//		{
	//			return true;
	//		}
	//		else
	//		{
	//			return false;
	//		}
	//	}
	//	*outValue = myValue;
	//	return true;
	//}



	//inline AnyValueInputPin::AnyValueInputPin(std::string_view aName) noexcept :
	//	myLinkedPin(nullptr),
	//	Pin(aName)
	//{
	//}
	//inline AnyValueInputPin::~AnyValueInputPin() noexcept
	//{
	//	Unlink();
	//}
	//inline void AnyValueInputPin::Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const
	//{
	//	aWriter;
	//	aContext;
	//}
	//inline void AnyValueInputPin::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	//{
	//	aReader;
	//	aContext;
	//}
	//inline PinType AnyValueInputPin::GetType() const
	//{
	//	return "ANY_VALUE_INPUT_PIN";
	//}
	//inline PIN_KIND AnyValueInputPin::GetKind() const
	//{
	//	return PIN_KIND_INPUT;
	//}
	//inline bool AnyValueInputPin::IsLinked(const Pin* aPin) const
	//{
	//	return myLinkedPin != nullptr && myLinkedPin == aPin;
	//}
	//inline bool AnyValueInputPin::CanLink(const Pin* aPin) const
	//{
	//	if (myLinkedPin != nullptr)
	//	{
	//		return false;
	//	}
	//	if (dynamic_cast<const SomethingOutputPin*>(aPin) == nullptr)
	//	{
	//		return false;
	//	}
	//	return true;
	//}
	//inline bool AnyValueInputPin::Link(Pin* aPin)
	//{
	//	if (not CanLink(aPin))
	//	{
	//		return false;
	//	}
	//	myLinkedPin = aPin;
	//	return false;
	//}
	//inline bool AnyValueInputPin::Unlink(const Pin* aPin)
	//{
	//	if (myLinkedPin == aPin)
	//	{
	//		myLinkedPin = nullptr;
	//		return true;
	//	}
	//	return false;
	//}
	//inline size_t AnyValueInputPin::Unlink()
	//{
	//	if (myLinkedPin != nullptr)
	//	{
	//		myLinkedPin = nullptr;
	//		return 1;
	//	}
	//	return 0;
	//}
	//template<class _Ty>
	//inline bool AnyValueInputPin::TryEvaluate(_Ty* outValue) const
	//{
	//	if (myLinkedPin == nullptr)
	//	{
	//		return false;
	//	}
	//	CommonUtilities::Something something;
	//	if (not static_cast<SomethingOutputPin* const>(myLinkedPin)->Evaluate(&something))
	//	{
	//		return false;
	//	}

	//	if (not something.IsType<_Ty>())
	//	{
	//		return false;
	//	}

//	*outValue = *something.Get<_Ty>();
	//	return true;
	//}
}