#pragma once
#include "../Resources/CardResource.h"
#include <Implementations/CardGame/Card.h>

namespace scriptgraph
{
	class Context;
	class ScriptGraph;
}

namespace shared
{
	class ScriptedCard : public cardgame::Card
	{
	public:
		ScriptedCard(scriptgraph::Context* aContext, const CardResource& aResource);
		~ScriptedCard();

		virtual cardgame::ResourceCount GetPlayCost() const override;
		virtual bool CanBePlayed() const override;
		virtual const char* GetName() const override;
		virtual const char* GetDescription() const override;

		const assets::ResourceID& GetScriptGraphResourceId() const noexcept;
		scriptgraph::ScriptGraph* GetScriptGraph() const noexcept;

	protected:
		void OnInit() override;
		bool OnEvent(CommonUtilities::StringHash aEvent, const CommonUtilities::Something& aData) override;

	private:
		cardgame::ResourceCount myCost;
		std::string myName;
		std::string myDesc;

		assets::ResourceID myScriptGraphId;

		scriptgraph::Context* myContext;
		std::unique_ptr<scriptgraph::ScriptGraph> myScriptGraph;
	};
}