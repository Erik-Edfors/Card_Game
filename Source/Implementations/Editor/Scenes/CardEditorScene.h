#pragma once
#include <Core/Engine/Scene.h>

#include <memory>

namespace ax
{
	namespace NodeEditor
	{
		struct EditorContext;
	}
}

namespace scriptgraph
{
	class ScriptGraph;
}

namespace scriptgrapheditor
{
	class ScriptGraphEditor;
}

namespace editor
{
	class EditorApp;

	class CardEditorScene : public Scene
	{
	public:
		CardEditorScene(EditorApp* aApp);
		~CardEditorScene();

		EditorApp& GetApp() const noexcept;

	protected:
		virtual void OnInit() override;
		virtual void OnUpdate(float aDeltaTime) override;

	private:
		void SaveDialog();
		void OpenDialog();

		EditorApp* myApp;

		std::unique_ptr<scriptgraph::ScriptGraph> myScriptGraph;
		std::unique_ptr<scriptgrapheditor::ScriptGraphEditor> myScriptGraphEditor;
	};
}