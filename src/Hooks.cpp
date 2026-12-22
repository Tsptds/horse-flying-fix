#include "Hooks.h"
namespace this_plugin {
    void Hooks::install() {
        InitHavokHook<0>::install(RE::VTABLE_Character[0], "Character");
        InitHavokHook<1>::install(RE::VTABLE_PlayerCharacter[0], "PlayerCharacter");
    }

    void Hooks::reapplyMountCollision(RE::Actor* a_rider) {
        RE::ActorPtr mount;
        if (!a_rider || !a_rider->IsOnMount() || !a_rider->GetMount(mount) || !mount) {
            return;
        }

        RE::CFilter mountFilter{};
        mount->GetCollisionFilterInfo(mountFilter);
        const auto group = mountFilter.GetSystemGroup();
        if (group == 0) {
            return;  // the game's mount setup skips this case too
        }

        // Same as the mount setup: rider 3D on kBipedNoCC in the horse's group.
        // The player has two 3D roots; SetScale changes both.
        RE::NiAVObject* lastRoot = nullptr;
        for (const bool firstPerson : {false, true}) {
            auto root = a_rider->Get3D(firstPerson);
            if (root && root != lastRoot) {
                root->SetCollisionLayerAndGroup(RE::COL_LAYER::kBipedNoCC, group);
                lastRoot = root;
            }
        }

        RE::CFilter riderFilter{};
        a_rider->GetCollisionFilterInfo(riderFilter);
        INFO("Re-applied mount collision group {} to rider {:08X} (mount {:08X}, rider controller filter {:08X})", group,
             a_rider->GetFormID(), mount->GetFormID(), riderFilter.filter);
    }
}
