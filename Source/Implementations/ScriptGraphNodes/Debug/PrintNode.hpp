#pragma once
#include "../ExecutableNode.h"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PrintNode : public ExecutableNode
	{
	public:
		PrintNode();
		~PrintNode();

	protected:
		void OnInit() override;
		void OnExec() override;

	private:
		static void Executor(const scriptgraph::FlowInputPin::CallbackData& aData);

		scriptgraph::ValueInputPin<std::string>* myInput;
	};
}