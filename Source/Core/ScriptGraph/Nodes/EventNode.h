#pragma once
#include "../Node.h"
#include "../Pins/FlowPin.hpp"
#include "../ScriptGraph.h"

namespace scriptgraph
{
	class EventNode : public Node
	{
	public:
		EventNode();
		~EventNode();

		static constexpr size_t MAX_LENGTH_EVENT_NAME = 255;

		void Run();

		void SetEvent(std::string_view aEvent);
		const char* GetEvent() const noexcept;

	protected:

		void OnInit() override;
		void OnSerialize(CommonUtilities::Writer& aWriter, Context* aContext) override;
		void OnDeserialize(CommonUtilities::Reader& aReader, Context* aContext) override;

	private:
		static void OnEvent(const ScriptGraph::EventCallbackData& aData);

		std::string myEvent;
		ScriptGraph::CallbackId myCallbackId;
		FlowOutputPin* myFlowOutput;
	};
}