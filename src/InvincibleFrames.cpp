#include "InvincibleFrames.h"

namespace SFG
{
	void InvincibleFrames::from_json(const json& j)
	{
		j.at("Duration").get_to(duration);
		duration = std::max(duration, 0.f);
	}

	bool InvincibleFrames::IsActorInvincible(const RE::Actor* a_actor, RE::hkbClipGenerator* a_clip)
	{
		InvincibleFrames iFrames;
		return a_clip && iFrames.ParseDataFromClip(a_clip);
	}

}