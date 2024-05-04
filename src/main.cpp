#include "Hooks.h"

DLLEXPORT bool SKSEAPI SKSEPlugin_Load(const SKSE::LoadInterface* a_skse)
{
#ifndef NDEBUG
	while (!IsDebuggerPresent()) {
		Sleep(100);
	}
#endif

	DKUtil::Logger::Init(Plugin::NAME, REL::Module::get().version().string());

	//REL::Module::reset();
	SKSE::Init(a_skse);

	INFO("{} v{} loaded", Plugin::NAME, Plugin::Version);

	// do stuff
	auto g_message = SKSE::GetMessagingInterface();
	if (!g_message) {
		ERROR("Messaging Interface Not Found!");
		return false;
	}

	g_message->RegisterListener([](SKSE::MessagingInterface::Message* msg) {
		if (msg->type == SKSE::MessagingInterface::kPostLoad) {
			//Invincible Frames Hook
			static constexpr auto IFrameDLLName = "MaxsuIFrame.dll";
			auto IFramePlugin = GetModuleHandleA(IFrameDLLName);
			if (IFramePlugin) {
				WARN("Plugin \"{}\" Loaded, disable InvincibleFrames Hook!", IFrameDLLName);
			} else {
				SFG::InvincibleFramesHook::InstallHook();
			}

			//Noclip Frames Hook
			SFG::NoclipFramesHook::InstallHook();
		}
	});

	return true;
}
