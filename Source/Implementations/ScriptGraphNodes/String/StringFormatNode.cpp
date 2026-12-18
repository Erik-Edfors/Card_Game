#include "StringFormatNode.h"

#include <format>

namespace nodes
{
	static std::string locFormat(std::string_view aFormat, std::string* aArgs, size_t aNumArgs)
	{
		std::string_view arguments[32] = {};

		for (size_t i = 0; i < aNumArgs; i++)
		{
			arguments[i] = aArgs[i];
		}

		return std::vformat(
			aFormat,
			std::make_format_args(
				arguments[0],
				arguments[1],
				arguments[2],
				arguments[3],
				arguments[4],
				arguments[5],
				arguments[6],
				arguments[7],
				arguments[8],
				arguments[9],
				arguments[10],
				arguments[11],
				arguments[12],
				arguments[13],
				arguments[14],
				arguments[15],
				arguments[16],
				arguments[17],
				arguments[18],
				arguments[19],
				arguments[20],
				arguments[21],
				arguments[21],
				arguments[23],
				arguments[24],
				arguments[25],
				arguments[26],
				arguments[27],
				arguments[28],
				arguments[29],
				arguments[30],
				arguments[31]
			)
		);
	}


	StringFormatNode::StringFormatNode() :
		myFormatInput(nullptr),
		myResultOutput(nullptr)
	{
	}
	StringFormatNode::~StringFormatNode()
	{
	}

	bool StringFormatNode::AddArgument()
	{
		size_t index = myArgumentsPin.size();
		if (index >= MAX_ARGUMENTS_COUNT)
		{
			return false;
		}
		myArgumentsPin.push_back(AddPin<scriptgraph::ValueInputPin<std::string>>(std::to_string(index)));

		return true;
	}
	bool StringFormatNode::RemoveArgument()
	{
		if (not myArgumentsPin.empty())
		{
			RemovePin(myArgumentsPin.back());
			myArgumentsPin.pop_back();
			return true;
		}
		else
		{
			return false;
		}
	}

	void StringFormatNode::OnInit()
	{
		myFormatInput = AddPin<scriptgraph::ValueInputPin<std::string>>("Format");
		myResultOutput = AddPin<scriptgraph::ValueOutputPin<std::string>>("Result");
		myResultOutput->SetCallback(&Evaluator, this);
	}
	void StringFormatNode::OnSerialize(CommonUtilities::Writer& aWriter, scriptgraph::Context* aContext)
	{
		aWriter;
		aContext;

		//TODO: Implement.

		size_t numArgPins = myArgumentsPin.size();

		CommonUtilities::Serializer serializer;
		if (not serializer.Write(numArgPins, aWriter))
		{
			//TODO: Log error.
		}
	}
	void StringFormatNode::OnDeserialize(CommonUtilities::Reader& aReader, scriptgraph::Context* aContext)
	{
		aReader;
		aContext;

		//TODO: Implement.

		size_t numArgPins = 0;
		CommonUtilities::Serializer serializer;
		if (not serializer.Read(numArgPins, aReader, sizeof(numArgPins)))
		{
			//TODO: Log error.
		}

		for (size_t i = 0; i < numArgPins; i++)
		{
			AddArgument();
		}
	}
	bool StringFormatNode::Evaluator(const scriptgraph::ValueOutputPin<std::string>::EvaluationCallbackData& aData, std::string* outValue)
	{
		StringFormatNode& node = *reinterpret_cast<StringFormatNode*>(aData.UserData);

		std::string format;
		if (not node.myFormatInput->Evaluate(&format))
		{
			return false;
		}

		std::vector<std::string> formatArgs;
		for (size_t i = 0; i < node.myArgumentsPin.size(); i++)
		{
			std::string arg;
			if (node.myArgumentsPin[i]->Evaluate(&arg))
			{
				formatArgs.push_back(arg);
			}
			else
			{
				formatArgs.push_back("EVALUATION ERROR!");
			}
		}

		*outValue = locFormat(format, formatArgs.data(), formatArgs.size());

		return true;
	}
}
