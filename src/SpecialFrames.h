#pragma once
#include "nlohmann/json.hpp"

namespace SFG
{
	using json = nlohmann::json;

	class SpecialFrames
	{
	protected:
		SpecialFrames() = default;

		virtual void from_json(const json& j) = 0;

		float startTime = 0.f;
		float duration = 0.f;

	public:
		virtual const std::string GetPrefix() const = 0;
		virtual bool ParseDataFromClip(const RE::hkbClipGenerator* a_clip);
		virtual bool WithInLocalTime(const float a_localTime) const;
	};

}