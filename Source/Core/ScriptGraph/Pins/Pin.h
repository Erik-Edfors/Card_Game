#pragma once
#include "../Defines.h"
#include "../Stack.h"
#include <Core/CommonUtilities/IO/Reader.hpp>
#include <Core/CommonUtilities/IO/Writer.hpp>

#include <string>

struct TextureAsset;

namespace scriptgraph
{
	class Context;
	class ScriptGraph;
	class Node;
	struct StackContext;

	class Pin
	{
		friend class Context;
	public:
		Pin() noexcept;
		virtual ~Pin();

		// Returns the name of the Pin.
		const char* GetName() const noexcept;
		// Returns a unique identifier for the kind of pin this is.
		PinType GetType() const noexcept;
		// Returns the id of the pin.
		PinId GetId() const noexcept;
		// Returns the owning Node of the pin.
		Node& GetNode() const noexcept;
		// Returns the owning ScriptGraph of the pin.
		ScriptGraph& GetScriptGraph() const noexcept;

		virtual void Serialize(CommonUtilities::Writer& aWriter, Context* aContext) const = 0;
		virtual void Deserialize(CommonUtilities::Reader& aReader, Context* aContext) = 0;

		// Returns the kind of Pin.
		virtual PIN_KIND GetKind() const = 0;

		// Returns if a pin is linked.
		virtual bool IsLinked(const Pin* aPin) const = 0;
		// Returns if this pin is linked to any other pin.
		virtual bool IsLinked() const = 0;
		// Returns if Link(aPin) is expected to succeed.
		virtual bool CanLink(const Pin* aPin) const = 0;
		// Links this pin with another. Should return false if linking is disallowed.
		virtual bool Link(Pin* aPin) = 0;
		// Unlinks a pin from this one. Should return true only if a pin was actually unlinked.
		//   When implementing, should unlink both Pins in a link. Use IsLinked to avoid infinite loops.
		virtual bool Unlink(Pin* aPin) = 0;
		// Unlinks all pins from this one. Should return number of pins unlinked by this action.
		//   When implementing, should unlink both Pins in a link. Use IsLinked to avoid infinite loops.
		virtual size_t Unlink() = 0;

	protected:
		void PushStack(const StackContext& aStackContext) const;
		void PopStack() const;

	private:
		void Initialize(Node* aNode, PinType aType, PinId aId, std::string_view aName) noexcept;

		PinType myType;
		PinId myId;
		Node* myNode;
		std::string myName;
	};
}