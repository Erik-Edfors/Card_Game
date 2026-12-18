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


namespace editor
{
	class EditorApp;
	class ScriptGraphEditor;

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
		EditorApp* myApp;

		::ax::NodeEditor::EditorContext* myEditorContext;

		std::unique_ptr<ScriptGraphEditor> myScriptGraphEditor;
	};
}