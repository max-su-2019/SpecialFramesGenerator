#include "Functions.h"

namespace SFG
{
	static inline RE::hkbClipGenerator* ToClipGenerator(RE::hkbNode* a_node)
	{
		constexpr char CLASS_NAME[] = "hkbClipGenerator";

		if (a_node && a_node->GetClassType()) {
			if (_strcmpi(a_node->GetClassType()->name, CLASS_NAME) == 0)
				return skyrim_cast<RE::hkbClipGenerator*>(a_node);
		}

		return nullptr;
	}

	RE::hkbClipGenerator* GetClipGenerator(const RE::Actor* a_actor)
	{
		if (!a_actor || !a_actor->Is3DLoaded())
			return nullptr;

		RE::BSAnimationGraphManagerPtr graphMgr;
		if (a_actor->GetAnimationGraphManager(graphMgr) && graphMgr) {
			auto behaviourGraph = graphMgr->graphs[0] ? graphMgr->graphs[0]->behaviorGraph : nullptr;
			auto activeNodes = behaviourGraph ? behaviourGraph->activeNodes : nullptr;
			if (activeNodes) {
				for (auto nodeInfo : *activeNodes) {
					auto nodeClone = nodeInfo.nodeClone;
					if (nodeClone && nodeClone->GetClassType()) {
						auto clipGenrator = ToClipGenerator(nodeClone);
						if (clipGenrator) {
							return clipGenrator;
						}
					}
				}
			}
		}

		return nullptr;
	}

}