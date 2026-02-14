#include "Rando.h"
#include "2s2h/GameInteractor/GameInteractor.h"
#include "Rando/ActorBehavior/ActorBehavior.h"
#include "Rando/MiscBehavior/MiscBehavior.h"
#include "Rando/MiscBehavior/ClockShuffle.h"
#include "Rando/Spoiler/Spoiler.h"
#include "2s2h/ShipInit.hpp"
#include <libultraship/libultraship.h>
// CheckTracker requires Ship::GuiWindow from the new libultraship API (ship/window/gui/GuiWindow.h).
// Re-enable once the Waterdish libultraship fork is updated.
#ifndef RANDO_CHECK_TRACKER_DISABLED
#define RANDO_CHECK_TRACKER_DISABLED
#endif
#ifndef RANDO_CHECK_TRACKER_DISABLED
#include "Rando/CheckTracker/CheckTracker.h"
#endif

// When a save is loaded, we want to unregister all hooks and re-register them if it's a rando save
void OnSaveLoadHandler(s16 fileNum) {
    Rando::MiscBehavior::OnFileLoad();
    Rando::ActorBehavior::OnFileLoad();
#ifndef RANDO_CHECK_TRACKER_DISABLED
    Rando::CheckTracker::OnFileLoad();
#endif
    Rando::ClockShuffle::OnFileLoad();

    // Re-initalizes enhancements that are effected by the save being rando or not
    ShipInit::Init("IS_RANDO");
}

// Entry point for the module, run once on game boot
void Rando::Init() {
    Rando::Spoiler::RefreshOptions();
    Rando::MiscBehavior::Init();
    Rando::ActorBehavior::Init();
#ifndef RANDO_CHECK_TRACKER_DISABLED
    Rando::CheckTracker::Init();
#endif
    // FileDropMgr is a new API added in the restructured libultraship.
    // Spoiler file drops are not supported on Android; re-enable on desktop once LUS is updated.
#ifndef __ANDROID__
    Ship::Context::GetInstance()->GetFileDropMgr()->RegisterDropHandler(Rando::Spoiler::HandleFileDropped);
#endif

    GameInteractor::Instance->RegisterGameHook<GameInteractor::OnSaveLoad>(OnSaveLoadHandler);
}

RandoCheckId Rando::FindItemPlacement(RandoItemId randoItemId) {
    for (auto& [randoCheckId, check] : Rando::StaticData::Checks) {
        if (RANDO_SAVE_CHECKS[randoCheckId].randoItemId == randoItemId) {
            return randoCheckId;
        }
    }

    return RC_UNKNOWN;
}
