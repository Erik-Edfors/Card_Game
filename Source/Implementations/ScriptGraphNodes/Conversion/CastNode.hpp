#pragma once
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <sstream>

namespace nodes
{
	template<class _FromTy, class _ToTy>
	class CastNode : public scriptgraph::Node
	{
	public:
		CastNode();
		~CastNode();

	protected:
		void OnInit() override;

	private:
		static bool Evaluator(const scriptgraph::ValueOutputPin<_ToTy>::EvaluationCallbackData& aData, _ToTy* outValue);

		static _ToTy Cast(const _FromTy& aValue);

		scriptgraph::ValueInputPin<_FromTy>* myInput;
		scriptgraph::ValueOutputPin<_ToTy>* myOutput;
	};

	template<class _FromTy, class _ToTy>
	inline CastNode<_FromTy, _ToTy>::CastNode() :
		myInput(nullptr),
		myOutput(nullptr)
	{
	}
	template<class _FromTy, class _ToTy>
	inline CastNode<_FromTy, _ToTy>::~CastNode()
	{
	}

	template<class _FromTy, class _ToTy>
	inline void CastNode<_FromTy, _ToTy>::OnInit()
	{
		myInput = AddPin<scriptgraph::ValueInputPin<_FromTy>>("In");
		myOutput = AddPin<scriptgraph::ValueOutputPin<_ToTy>>("Out");

		myOutput->SetCallback(&Evaluator, this);
	}

	template<class _FromTy, class _ToTy>
	inline bool CastNode<_FromTy, _ToTy>::Evaluator(const scriptgraph::ValueOutputPin<_ToTy>::EvaluationCallbackData& aData, _ToTy* outValue)
	{
		CastNode<_FromTy, _ToTy>& node = *reinterpret_cast<CastNode<_FromTy, _ToTy>*>(aData.UserData);

		_FromTy from = {};
		if (not node.myInput->Evaluate(&from))
		{
			return false;
		}

		*outValue = Cast(from);

		return true;
	}

	template<class _FromTy, class _ToTy>
	inline _ToTy CastNode<_FromTy, _ToTy>::Cast(const _FromTy& aValue)
	{
		return static_cast<_ToTy>(aValue);
	}

	// String casts
	template<>
	inline std::string CastNode<char, std::string>::Cast(const char& aValue)
	{
		return std::string{ aValue };
	}
	template<>
	inline std::string CastNode<int, std::string>::Cast(const int& aValue)
	{
		return std::to_string(aValue);
	}
	template<>
	inline std::string CastNode<float, std::string>::Cast(const float& aValue)
	{
		return std::to_string(aValue);
	}
	template<>
	inline std::string CastNode<bool, std::string>::Cast(const bool& aValue)
	{
		return std::to_string(aValue);
	}

	// Char casts
	template<>
	inline char CastNode<std::string, char>::Cast(const std::string& aValue)
	{
		return aValue.empty() ? '\0' : aValue.front();
	}

	// Int casts
	template<>
	inline int CastNode<std::string, int>::Cast(const std::string& aValue)
	{
		try
		{
			return std::stoi(aValue);
		}
		catch (std::exception)
		{
			return 0;
		}
	}

	// Float casts
	template<>
	inline float CastNode<std::string, float>::Cast(const std::string& aValue)
	{
		try
		{
			return std::stof(aValue);
		}
		catch (std::exception)
		{
			return 0;
		}
	}

	// Bool casts
	template<>
	inline bool CastNode<std::string, bool>::Cast(const std::string& aValue)
	{
		switch (aValue.size())
		{
		case 0: return false;
		case 1: return aValue.front() == '1';
		case 4:
		{
			char buffer[5] = {};
			buffer[4] = '\0';

			std::transform(
				aValue.begin(),
				aValue.end(),
				buffer,
				[](char c) {
					return static_cast<char>(std::tolower(c));
				}
			);
			return std::strcmp(buffer, "true") == 0;
		}
		default: return false;
		}
	}

}