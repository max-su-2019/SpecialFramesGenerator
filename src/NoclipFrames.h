#pragma once
#include "SpecialFrames.h"

namespace SFG
{
	class NoclipFrames : public SpecialFrames
	{
		NoclipFrames() = default;
		virtual void from_json(const json& j) override;

		std::set<RE::COL_LAYER> fliteredLayers = { RE::COL_LAYER::kCharController };

	public:
		virtual const std::string GetPrefix() const override { return "SpecialFrames_Noclip"; };

		static bool IsActorNoclip(RE::Actor* a_actor, RE::COL_LAYER a_layer);
	};

}