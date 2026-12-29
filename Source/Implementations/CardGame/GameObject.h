#pragma once
#include "Commands.h"

namespace cardgame
{
	class Game;
	class Task;

	class GameObject
	{
	protected:
		static bool PushTask(Game& aGame, Task* aTask);
		static bool RetractTask(Game& aGame, Task* aTask);

		static bool Do(Game& aGame, RunScriptCommand aCommand, RunScriptCommand::Result* outResult = nullptr);

		static bool Do(Game& aGame, PlayCommand aCommand, PlayCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, MoveCardCommand aCommand, MoveCardCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, CreateCardCommand aCommand, CreateCardCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, RemoveCardCommand aCommand, RemoveCardCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, CreateLocationCommand aCommand, CreateLocationCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, RemoveLocationCommand aCommand, RemoveLocationCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, CreatePlayerCommand aCommand, CreatePlayerCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, RemovePlayerCommand aCommand, RemovePlayerCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, StartCommand aCommand, StartCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, EndTurnCommand aCommand, EndTurnCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, HealPlayerCommand aCommand, HealPlayerCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, DamagePlayerCommand aCommand, DamagePlayerCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, AddPlayerResourcesCommand aCommand, AddPlayerResourcesCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, RemovePlayerResourcesCommand aCommand, RemovePlayerResourcesCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, SetPlayerNameCommand aCommand, SetPlayerNameCommand::Result* outResult = nullptr);

		static bool Do(Game& aGame, SetSeedCommand aCommand, SetSeedCommand::Result* outResult = nullptr);
		static bool Do(Game& aGame, GenerateUniformRandomIntegerCommand aCommand, GenerateUniformRandomIntegerCommand::Result* outResult = nullptr);
	};
}