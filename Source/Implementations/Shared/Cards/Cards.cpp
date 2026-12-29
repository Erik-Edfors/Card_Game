#include "Shared.pch.h"
#include "Cards.h"
#include "Resources/CardResource.h"

#include "ResourceCard.h"
#include "DamageCard.h"
#include "ShieldCard.h"
#include "SacrificeCard.h"
#include "DestroyCard.h"
#include "ScriptedCard.h"

#include <Implementations/CardGame/Game.h>
#include <Implementations/CardGame/CardFactory.h>

#include <Core/Assets/AssetManager.h>
#include <Core/Engine/Engine.h>

namespace shared
{
	struct _ScriptedCardData
	{
		scriptgraph::Context* Context;
		const CardResource* CardResource;
	};

	static std::unique_ptr<cardgame::Card> CardConstructor(const CommonUtilities::Something& aUserData)
	{
		const _ScriptedCardData* data = aUserData.Get<_ScriptedCardData>();
		if (data == nullptr)
		{
			return nullptr;
		}

		return std::make_unique<ScriptedCard>(data->Context, *data->CardResource);
	}

	void RegisterCards(Engine& aEngine, cardgame::CardFactory& aCardFactory)
	{
		//aCardFactory.RegisterCard<ResourceCard>(cardgame::CardFactoryID("CORE_RESOURCE_CARD"_hash));
		aCardFactory.RegisterCard<DamageCard>(cardgame::CardFactoryID("CORE_DAMAGE_CARD"_hash));
		//aCardFactory.RegisterCard<ShieldCard>(cardgame::CardFactoryID("CORE_SHIELD_CARD"_hash));
		aCardFactory.RegisterCard<SacrificeCard>(cardgame::CardFactoryID("CORE_SACRIFICE_CARD"_hash));
		//aCardFactory.RegisterCard<DestroyCard>(cardgame::CardFactoryID("CORE_DESTROY_CARD"_hash));
		//aCardFactory.RegisterCard<ScriptedCard>(cardgame::CardFactoryID("CORE_SCRIPTED_CARD"_hash));

		assets::AssetManager::GetRegistry<CardResource>().ForEach(
			[&aEngine, &aCardFactory](const assets::ResourceID& aId, const CardResource& aCardResource) {

				_ScriptedCardData data{
					.Context = &aEngine.GetScriptGraphContext(),
					.CardResource = &aCardResource
				};

				aCardFactory.RegisterCard<ScriptedCard>(cardgame::CardFactoryID(CommonUtilities::StringHash(aId.GetString())), &CardConstructor, std::move(data));
			}
		);
	}
}
