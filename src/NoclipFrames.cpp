#include "NoclipFrames.h"
#include "Functions.h"

namespace SFG
{
	void NoclipFrames::from_json(const json& j)
	{
		j.at("Duration").get_to(duration);
		duration = std::max(duration, 0.f);

		if (j.contains("FliteredLayers"))
			fliteredLayers = j.at("FliteredLayers").get<std::set<RE::COL_LAYER>>();
	}

	bool NoclipFrames::IsActorNoclip(RE::Actor* a_actor, RE::COL_LAYER a_layer)
	{
		auto clip = GetClipGenerator(a_actor);
		if (!clip) {
			return false;
		}

		NoclipFrames noclipFrame;
		if (noclipFrame.ParseDataFromClip(clip)) {
			if (noclipFrame.fliteredLayers.contains(a_layer)) {
				return true;
			}
		}

		return false;
	}

}