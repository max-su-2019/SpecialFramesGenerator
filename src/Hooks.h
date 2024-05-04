#pragma once
#include "Functions.h"

namespace SFG
{
	class InvincibleFramesHook
	{
	public:
		static void InstallHook()
		{
			SKSE::AllocTrampoline(1 << 4);
			auto& trampoline = SKSE::GetTrampoline();
			func = trampoline.write_call<5>(REL::RelocationID(37673, 38627).address() + REL::Relocate(0x45, 0x47), Hook_IsGhost);
			func = trampoline.write_call<5>(REL::RelocationID(36715, 37725).address() + REL::Relocate(0x2A, 0x22), Hook_IsGhost);
			func = trampoline.write_call<5>(REL::RelocationID(39428, 40504).address() + REL::Relocate(0x14, 0x14), Hook_IsGhost);
		}

	private:
		static bool Hook_IsGhost(const RE::Actor* a_actor);

		static inline REL::Relocation<decltype(Hook_IsGhost)> func;
	};

	class NoclipFramesHook
	{
	public:
		static void InstallHook()
		{
			REL::Relocation<std::uintptr_t> Vtbl{ REL::ID(289509) };  //1.5.97 179e3b0
			func = Vtbl.write_vfunc(0x1, &Hook_IsCollisionEnabled);
			INFO("Hook_IsCollisionEnabled");
		}

	private:
		static bool& Hook_IsCollisionEnabled(RE::hkpCollidableCollidableFilter* a_filter, bool& a_result, const RE::hkpCollidable& a_collidableA, const RE::hkpCollidable& a_collidableB);

		static inline REL::Relocation<decltype(&Hook_IsCollisionEnabled)> func;
	};
}
