#pragma once
#include "Pin.h"

namespace scriptgraph
{
	class FlowOutputPin;

	class FlowInputPin : public Pin
	{
	public:
		struct CallbackData
		{
			void* UserData;
		};
		using Callback = void(*)(const CallbackData& aData);

		FlowInputPin();
		~FlowInputPin();

		void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const override;
		void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

		PIN_KIND GetKind() const override;

		bool IsLinked(const Pin* aPin) const override;
		bool IsLinked() const override;
		bool CanLink(const Pin* aPin) const override;
		bool Link(Pin* aPin) override;
		bool Unlink(Pin* aPin) override;
		size_t Unlink() override;

		void SetCallback(Callback aCallback, void* aUserData);

		void Invoke() const;

	private:
		std::vector<FlowOutputPin*> myLinkedPins;

		Callback myCallback;
		CallbackData myCallbackData;
	};

	class FlowOutputPin : public Pin
	{
	public:
		FlowOutputPin();
		~FlowOutputPin();

		void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const override;
		void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

		PIN_KIND GetKind() const override;

		bool IsLinked(const Pin* aPin) const override;
		bool IsLinked() const override;
		bool CanLink(const Pin* aPin) const override;
		bool Link(Pin* aPin) override;
		bool Unlink(Pin* aPin) override;
		size_t Unlink() override;

		void Invoke();

	private:
		FlowInputPin* myLinkedPin;
	};



	inline FlowInputPin::FlowInputPin() :
		myCallback(nullptr),
		myCallbackData({ .UserData = nullptr })
	{
	}
	inline FlowInputPin::~FlowInputPin()
	{
		Unlink();
	}

	inline void FlowInputPin::Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const
	{
		aWriter;
		aContext;
	}
	inline void FlowInputPin::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		aReader;
		aContext;
	}

	inline PIN_KIND FlowInputPin::GetKind() const
	{
		return PIN_KIND_INPUT;
	}

	inline bool FlowInputPin::IsLinked(const Pin* aPin) const
	{
		for (const FlowOutputPin* pin : myLinkedPins)
		{
			if (pin == aPin)
			{
				return true;
			}
		}
		return false;
	}
	inline bool FlowInputPin::IsLinked() const
	{
		return not myLinkedPins.empty();
	}
	inline bool FlowInputPin::CanLink(const Pin* aPin) const
	{
		if (dynamic_cast<const FlowOutputPin*>(aPin) == nullptr)
		{
			return false;
		}
		for (const FlowOutputPin* pin : myLinkedPins)
		{
			if (pin == aPin)
			{
				return false;
			}
		}
		return true;
	}
	inline bool FlowInputPin::Link(Pin* aPin)
	{
		if (not CanLink(aPin) || not aPin->IsLinked(this) && not aPin->CanLink(this))
		{
			return false;
		}
		myLinkedPins.push_back(static_cast<FlowOutputPin*>(aPin));
		if (not aPin->IsLinked(this))
		{
			aPin->Link(this);
		}
		return true;
	}
	inline bool FlowInputPin::Unlink(Pin* aPin)
	{
		FlowOutputPin* pin = dynamic_cast<FlowOutputPin*>(aPin);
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
	inline size_t FlowInputPin::Unlink()
	{
		size_t count = myLinkedPins.size();
		std::vector<FlowOutputPin*> linkedPins = std::move(myLinkedPins);
		myLinkedPins = {};

		for (FlowOutputPin* pin : linkedPins)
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

	inline void FlowInputPin::SetCallback(Callback aCallback, void* aUserData)
	{
		myCallback = aCallback;
		myCallbackData = CallbackData{
			.UserData = aUserData
		};
	}

	inline void FlowInputPin::Invoke() const
	{
		if (myCallback != nullptr)
		{
			myCallback(myCallbackData);
		}
	}



	inline FlowOutputPin::FlowOutputPin() :
		myLinkedPin(nullptr)
	{
	}
	inline FlowOutputPin::~FlowOutputPin()
	{
		Unlink();
	}

	inline void FlowOutputPin::Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const
	{
		aWriter;
		aContext;
	}
	inline void FlowOutputPin::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		aReader;
		aContext;
	}

	inline PIN_KIND FlowOutputPin::GetKind() const
	{
		return PIN_KIND_OUTPUT;
	}

	inline bool FlowOutputPin::IsLinked(const Pin* aPin) const
	{
		return myLinkedPin != nullptr && myLinkedPin == aPin;
	}
	inline bool FlowOutputPin::IsLinked() const
	{
		return myLinkedPin != nullptr;
	}
	inline bool FlowOutputPin::CanLink(const Pin* aPin) const
	{
		return myLinkedPin == nullptr && dynamic_cast<const FlowInputPin*>(aPin) != nullptr;
	}
	inline bool FlowOutputPin::Link(Pin* aPin)
	{
		if (not CanLink(aPin) || not aPin->IsLinked(this) && not aPin->CanLink(this))
		{
			return false;
		}
		myLinkedPin = dynamic_cast<FlowInputPin*>(aPin);
		if (not aPin->IsLinked(this))
		{
			aPin->Link(this);
		}
		return true;
	}
	inline bool FlowOutputPin::Unlink(Pin* aPin)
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
	inline size_t FlowOutputPin::Unlink()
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

	inline void FlowOutputPin::Invoke()
	{
		if (myLinkedPin != nullptr)
		{
			StackContext context = {
				.InputPin = myLinkedPin,
				.OutputPin = this
			};
			PushStack(context);
			myLinkedPin->Invoke();
			PopStack();
		}
	}
}