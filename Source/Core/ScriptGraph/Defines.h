#pragma once
#include <vector>
#include <string>

#include <Core/CommonUtilities/Math/Vector4.hpp>
#include <Core/CommonUtilities/StringHash.hpp>
#include <Core/CommonUtilities/RefObject.hpp>
#include <Core/CommonUtilities/UUID.hpp>

namespace scriptgraph
{
	using NodeType = CommonUtilities::StringHash;
	using PinType = CommonUtilities::StringHash;
	using Event = CommonUtilities::StringHash;

	enum : unsigned char
	{
		PIN_KIND_INPUT,
		PIN_KIND_OUTPUT,
	};
	using PIN_KIND = unsigned char;

	using NodeId = CommonUtilities::UUID;
	using PinId = CommonUtilities::UUID;

	constexpr NodeId INVALID_NODE_ID = {};
	constexpr PinId INVALID_PIN_ID = {};
}