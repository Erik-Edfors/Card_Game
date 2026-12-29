#include "RemoveLocationCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	RemoveLocationCommandNode::RemoveLocationCommandNode() :
		myLocationIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	RemoveLocationCommandNode::~RemoveLocationCommandNode()
	{
	}
	void RemoveLocationCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myLocationIn = AddPin<scriptgraph::ValueInputPin<cardgame::LocationID>>("Location");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void RemoveLocationCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		cardgame::LocationID locationId;
		if (not myLocationIn->Evaluate(&locationId))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_REMOVE_LOCATION,
			.Command = {
				.RemoveLocation = {
					.Location = locationId,
					.RemoveCards = true
				}
			}
		};

		if (game->PushCommand(command))
		{
			mySucceededOut->SetDefaultValue(true);
		}
	}
}
