#pragma once

namespace this_plugin {
    class Hooks {
        public:
            static void install();

        private:
            // Actor::InitHavok rebuilds the character controller (SetScale, save load, race change...).
            // The rebuild puts a mounted rider's 3D back into its own collision group, so the rider's
            // capsule collides with the horse and pushes it up. Re-apply the horse's group afterwards.
            static void reapplyMountCollision(RE::Actor* a_rider);

            template <std::size_t ID>
            struct InitHavokHook {
                    static void thunk(RE::Actor* a_this) {
                        func(a_this);
                        reapplyMountCollision(a_this);
                    }

                    static inline REL::Relocation<decltype(thunk)> func;

                    static void install(REL::VariantID a_vtable, const char* a_name) {
                        REL::Relocation<std::uintptr_t> vtbl{a_vtable};
                        func = vtbl.write_vfunc(0x66, thunk);
                        INFO("InitHavok hook installed on {} vtable", a_name);
                    }
            };
    };
}
