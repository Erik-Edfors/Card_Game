#pragma once
#include <Core/ScriptGraph/Defines.h>
#include <Core/CommonUtilities/Math/Vector.h>

#include <unordered_map>
#include <map>
#include <filesystem>

struct TextureAsset;
struct ImFont;

namespace ax
{
	namespace NodeEditor
	{
		struct EditorContext;
	}
}

namespace scriptgraph
{
	class Context;
	class ScriptGraph;
	class Pin;
	class Node;
}

namespace editor
{
	class ScriptGraphEditor
	{
	public:
		struct NodeEditorCallbackData
		{
			scriptgraph::Node* Node;
			ScriptGraphEditor* Editor;
		};
		using NodeEditorCallback = void(*)(const NodeEditorCallbackData& aData);

		ScriptGraphEditor();
		~ScriptGraphEditor();

		void Initialize();

		bool Begin();

		void End();

		void InvokeEvent(scriptgraph::Event aEvent);

	private:
		struct _PinEditorData
		{
			const TextureAsset* UnlinkedIcon;
			const TextureAsset* LinkedIcon;
			CommonUtilities::Vector2f IconAttachmentPoint;
			CommonUtilities::Vector4f Color;
		};
		struct _NodeEditorData
		{
			std::string Name;
			CommonUtilities::Vector4f Color;
			NodeEditorCallback EditorCallback;
		};
		struct _Link
		{
			scriptgraph::PinId First;
			scriptgraph::PinId Second;
		};

		struct _ContextNodeItem
		{
			scriptgraph::NodeType Type;
		};
		struct _ContextMenu
		{
			std::map<std::string, _ContextMenu> SubMenues;
			std::vector<_ContextNodeItem> NodeItems;
		};

		static void EventNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData);


		void SetPinData(scriptgraph::PinType aPinType, _PinEditorData&& aData) noexcept;
		const _PinEditorData& GetPinData(scriptgraph::PinType aPinType) const noexcept;

		void SetNodeData(scriptgraph::NodeType aNodeType, _NodeEditorData&& aData) noexcept;
		const _NodeEditorData& GetNodeData(scriptgraph::NodeType aNodeType) const noexcept;

		void SetNodeContextMenuLocation(_ContextMenu* aContextMenu, scriptgraph::NodeType aType, const char* aPath);

		void OpenContextMenu(const _ContextMenu* aMenu);

		void SaveDialog();
		void OpenDialog();
		void ReloadLinks();

		bool SaveMetaData(const std::filesystem::path& aPath) const;
		bool LoadMetaData(const std::filesystem::path& aPath) const;

		void AddEvent(std::string_view aEvent) noexcept;
		void RemoveEvent(std::string_view aEvent) noexcept;

		ax::NodeEditor::EditorContext* myEditorContext;

		std::unordered_map<scriptgraph::PinType, _PinEditorData> myPinEditorDataMap;
		_PinEditorData myInvalidPinData;

		std::unordered_map<scriptgraph::NodeType, _NodeEditorData> myNodeEditorDataMap;
		_NodeEditorData myInvalidNodeData;

		std::map<std::string, size_t> myEvents;

		std::vector<std::unique_ptr<_Link>> myLinks;

		CommonUtilities::Vector2f myContextPosition;

		_ContextMenu myContextMenu;

		std::unique_ptr<scriptgraph::Context> myContext;
		std::unique_ptr<scriptgraph::ScriptGraph> myScriptGraph;
	};
}