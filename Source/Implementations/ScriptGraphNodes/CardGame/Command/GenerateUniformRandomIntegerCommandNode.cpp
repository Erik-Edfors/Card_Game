#include "GenerateUniformRandomIntegerCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	GenerateUniformRandomIntegerCommandNode::GenerateUniformRandomIntegerCommandNode() :
		myMinIn(nullptr),
		myMaxIn(nullptr),
		mySucceededOut(nullptr),
		myNumberOut(nullptr)
	{
	}
	GenerateUniformRandomIntegerCommandNode::~GenerateUniformRandomIntegerCommandNode()
	{
	}
	void GenerateUniformRandomIntegerCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myMinIn = AddPin<scriptgraph::ValueInputPin<int>>("Min");
		myMaxIn = AddPin<scriptgraph::ValueInputPin<int>>("Max");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
		myNumberOut = AddPin<scriptgraph::ValueOutputPin<int>>("Number");
	}
	void GenerateUniformRandomIntegerCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);
		myNumberOut->SetDefaultValue(0);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		int min;
		if (not myMinIn->Evaluate(&min))
		{
			return;
		}

		int max;
		if (not myMinIn->Evaluate(&max))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_GENERATE_RANDOM_UNIFORM_INTEGER,
			.Command = {
				.GenerateUniformRandomInteger = {
					.Min = min,
					.Max = max
				}
			}
		};

		cardgame::Command::Result result;
		if (game->PushCommand(command, &result))
		{
			mySucceededOut->SetDefaultValue(true);
			myNumberOut->SetDefaultValue(result.GenerateUniformRandomInteger.Number);
		}
	}
}
