#include "Hooks.h"
#include "InvincibleFrames.h"
#include "NoclipFrames.h"

namespace SFG
{
	bool InvincibleFramesHook::Hook_IsGhost(const RE::Actor* a_actor)
	{
		DEBUG("IsGhost Trigger!");

		auto clip = GetClipGenerator(a_actor);
		if (InvincibleFrames::IsActorInvincible(a_actor, clip)) {
			DEBUG("{}-{:x} In Annotations I-Frame!", a_actor->GetName(), a_actor->GetFormID());
			return true;
		}

		bool iframeActive = false, iframeSate = false;
		if (a_actor->GetGraphVariableBool("bIframeActive", iframeActive) && iframeActive && a_actor->GetGraphVariableBool("bInIframe", iframeSate) && iframeSate) {
			DEBUG("{}-{:x} In Behavior I-Frame!", a_actor->GetName(), a_actor->GetFormID());
			return true;
		}

		return func(a_actor);
	}

	bool& NoclipFramesHook::Hook_IsCollisionEnabled(RE::hkpCollidableCollidableFilter* a_filter, bool& a_result, const RE::hkpCollidable& a_collidableA, const RE::hkpCollidable& a_collidableB)
	{
		static auto GetActor = [](const RE::hkpCollidable& a_collidable) -> RE::Actor* {
			RE::hkpWorldObject* obj = a_collidable.GetOwner<RE::hkpWorldObject>();
			if (obj) {
				auto objRef = obj->GetUserData();
				return objRef ? objRef->As<RE::Actor>() : nullptr;
			}

			return nullptr;
		};

		a_result = func(a_filter, a_result, a_collidableA, a_collidableB);

		if (a_result) {
			auto actorA = GetActor(a_collidableA);
			if (actorA && NoclipFrames::IsActorNoclip(actorA, a_collidableB.GetCollisionLayer())) {
				a_result = false;
				return a_result;
			}
			/*
			auto actorB = GetActor(a_collidableB);
			if (actorB && NoclipFrames::IsActorNoclip(actorB, a_collidableA.GetCollisionLayer())) {
				a_result = false;
				return a_result;
			}
			*/
		}

		return a_result;
	}

}