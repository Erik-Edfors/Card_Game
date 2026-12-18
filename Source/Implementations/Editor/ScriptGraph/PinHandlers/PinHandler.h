#pragma once

struct TextureAsset;

namespace scriptgraph
{
	class Pin;
}

namespace editor
{
	class PinHandler
	{
	public:
		PinHandler();
		virtual ~PinHandler();

		const char* GetName() const;

		void SetIcon(const TextureAsset* aIcon) noexcept;
		const TextureAsset* GetIcon() const noexcept;

		void SetIconAttachmentX(float aX) noexcept;
		float GetIconAttachmentX() const noexcept;

		void SetIconAttachmentY(float aX) noexcept;
		float GetIconAttachmentY() const noexcept;

	private:
		scriptgraph::Pin* myPin;
		const TextureAsset* myIcon;

		float myIconAttachmentX;
		float myIconAttachmentY;
	};
}