#pragma once
#include "SpecialFrames.h"

namespace SFG
{
	class InvincibleFrames : public SpecialFrames
	{
		InvincibleFrames() = default;
		virtual void from_json(const json& j) override;

	public:
		virtual const std::string GetPrefix() const override { return "SpecialFrames_Invincible"; };

		static bool IsActorInvincible(const RE::Actor* a_actor, RE::hkbClipGenerator* a_clip);
	};

}