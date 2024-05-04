#include "SpecialFrames.h"

namespace SFG
{
	bool SpecialFrames::WithInLocalTime(const float a_localTime) const
	{
		return a_localTime >= startTime && a_localTime <= startTime + duration;
	}

	bool SpecialFrames::ParseDataFromClip(const RE::hkbClipGenerator* a_clip)
	{
		const auto prefix = GetPrefix();
		assert(prefix.size());

		if (!a_clip)
			return false;

		auto binding = a_clip ? a_clip->binding : nullptr;
		auto animation = binding ? binding->animation : nullptr;
		if (!animation || animation->annotationTracks.empty())
			return false;

		for (auto anno : animation->annotationTracks[0].annotations) {
			std::string_view text{ anno.text.c_str() };
			if (text.starts_with(prefix)) {
				try {
					auto j = json::parse(text.substr(prefix.size()));
					from_json(j);
					startTime = anno.time;
					if (WithInLocalTime(a_clip->localTime))
						return true;
				} catch (json::exception& ex) {
					ERROR("Caught an expection when convert annoation: {}", ex.what());
					continue;
				}
			}
		}

		return false;
	}

}