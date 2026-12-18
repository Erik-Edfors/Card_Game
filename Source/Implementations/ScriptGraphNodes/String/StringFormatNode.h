#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class StringFormatNode : public scriptgraph::Node
	{
	public:
		StringFormatNode();
		~StringFormatNode();

		static constexpr size_t MAX_ARGUMENTS_COUNT = 32;

		bool AddArgument();
		bool RemoveArgument();

	protected:
		void OnInit() override;
		void OnSerialize(CommonUtilities::Writer& aWriter, scriptgraph::Context* aContext) override;
		void OnDeserialize(CommonUtilities::Reader& aReader, scriptgraph::Context* aContext) override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<std::string>::EvaluationCallbackData& aData, std::string* outValue);

		scriptgraph::ValueInputPin<std::string>* myFormatInput;
		scriptgraph::ValueOutputPin<std::string>* myResultOutput;
		std::vector<scriptgraph::ValueInputPin<std::string>*> myArgumentsPin;
	};
}