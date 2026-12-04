#include <Hook.h>
#include <RaceManager.h>
#include <cstdint>

namespace MPL::Hooks
{
    const std::size_t kVampireLord = REL::Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99) ? 0x15A : 0x154;
    struct GetIsRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 22173, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x68, 0x0);
        static bool thunk(const RE::TESObjectREFR* actor, const RE::TESForm* race_form, [[maybe_unused]] void* unused, double& result)
        {
            if (actor && race_form)
            {
                auto rm = MPL::Managers::RaceManager::GetSingleton();
                if (actor->IsPlayerRef() && race_form->Is(RE::FormType::Race) && race_form->As<RE::TESRace>() == rm->GetOriginalLord())
                {
                    const auto npc = actor->As<RE::Actor>();
                    const auto race = race_form->As<RE::TESRace>();
                    if (race && npc && npc->GetActorRuntimeData().race != nullptr)
                    {
                        if (auto npc_race = npc->GetActorRuntimeData().race;
                            npc_race && rm->IsVampireLord(npc_race))
                        {
                            result = 1.0;
                        }
                    }
                }
            }
            if (result > 0)
            {
                if (RE::GetStaticTLSData()->consoleMode)
                {
                    RE::ConsoleLog::GetSingleton()->Print("GetIsRace >> %.2lf", result);
                }
                return true;
            }
            return func(actor, race_form, unused, result);
        }
        static void post_hook() { logger::info("Installed hooks for GetIsRace"); };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct GetIsRaceAddr
    {
        static inline constexpr REL::VariantID addr = REL::VariantID(0, 361561, 0);
        static bool thunk(RE::TESObjectREFR* obj, RE::TESForm* race_form,
            [[maybe_unused]] void* unused, double& result)
        {
            return GetIsRace::thunk(obj, race_form, unused, result);
        }
        static void post_hook()
        {
            logger::info("Installed hooks for GetIsRace (CallAddr)");
        };
    };

    struct GetPcIsRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 22179, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x66, 0x0);
        static bool thunk([[maybe_unused]] RE::TESObjectREFR* obj,
            RE::TESForm* race_form, [[maybe_unused]] void* unused,
            double& result)
        {
            return GetIsRace::thunk(RE::PlayerCharacter::GetSingleton(), race_form,
                unused, result);
        }
        static void post_hook() { logger::info("Installed hooks for GetPcIsRace"); };
    };

    struct TESNPC_IsValidHeadpart
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 24707, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x1F, 0x0);
        static bool thunk(const RE::BGSHeadPart* frm, RE::TESForm* rc)
        {
            auto* race = rc->As<RE::TESRace>();
            auto* rm = MPL::Managers::RaceManager::GetSingleton();
            if (rm->IsSupportedLord(race))
            {
                auto hr = rm->GetVampireRace(race);
                return func(frm, hr);
            }
            return func(frm, rc);
        };
        static void post_hook()
        {
            logger::info("Installed hooks for TESNPC::IsValidHeadpart");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct PlayerChar_IsValidHeadpart
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 52369, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0xDE, 0x0);
        static bool thunk(const RE::BGSHeadPart* frm, RE::TESForm* rc)
        {
            auto* race = rc->As<RE::TESRace>();
            auto* rm = MPL::Managers::RaceManager::GetSingleton();
            if (rm->IsSupportedLord(race))
            {
                auto hr = rm->GetVampireRace(race);
                return func(frm, hr);
            }
            return func(frm, rc);
        };
        static void post_hook()
        {
            logger::info("Installed hooks for PlayerCharacter::IsValidHeadpart");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct RSM_IsValidHeadpart
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 52409, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x3AC, 0x0);
        static bool thunk(const RE::BGSHeadPart* frm, RE::TESForm* rc)
        {
            auto* race = rc->As<RE::TESRace>();
            auto* rm = MPL::Managers::RaceManager::GetSingleton();
            if (rm->IsSupportedLord(race))
            {
                auto hr = rm->GetVampireRace(race);
                return func(frm, hr);
            }
            return func(frm, rc);
        };
        static void post_hook()
        {
            logger::info("Installed hooks for RSM::IsValidHeadpart");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct Load3D_TESRace_IsTransformRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 37177, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x183, 0x0);
        static bool thunk(RE::TESRace* me)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->IsVampireLord(me))
            {
                return true;
            }
            else
            {
                return func(me);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for TESRace::IsTransformationRace");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct FinishLoadGame_TESRace_IsTransformRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 37652, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0xfd6, 0x0);
        static bool thunk(RE::TESRace* me)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->IsVampireLord(me))
            {
                return true;
            }
            else
            {
                return func(me);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for TESRace::IsTransformationRace");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct SetRace_TESRace_IsTransformRace1
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 37925, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0xa4, 0x0);
        static bool thunk(RE::TESRace* me)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->IsVampireLord(me))
            {
                return true;
            }
            else
            {
                return func(me);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for TESRace::SetRace");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct SetRace_TESRace_IsTransformRace2
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 37925, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x105, 0x0);
        static bool thunk(RE::TESRace* me)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->IsVampireLord(me))
            {
                return true;
            }
            else
            {
                return func(me);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for TESRace::SetRace");
        };
        static inline REL::Relocation<decltype(thunk)> func;
    };
    struct OpenMenuHandler_ProcessButton_IsVampireLord
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 52249, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x1C1, 0x0);
        static RE::TESForm* thunk(uint32_t id)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            auto* plr = RE::PlayerCharacter::GetSingleton()->GetActorRuntimeData().race;
            if (RM->IsVampireLord(plr) && kVampireLord == id)
            {
                return plr;
            }
            else
            {
                return func(id);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for CharacterMenu::IsVampire");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct FavoritesMenuHandler_ProcessButton_IsVampireLord
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 52247, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x13C, 0x0);
        static RE::TESForm* thunk(uint32_t id)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            auto* plr = RE::PlayerCharacter::GetSingleton()->GetActorRuntimeData().race;
            if (RM->IsVampireLord(plr) && kVampireLord == id)
            {
                return plr;
            }
            else
            {
                return func(id);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for FavoritesMenu::IsVampire");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct IMenu_GetFromDOM
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 51532, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x13E, 0x0);
        static RE::TESForm* thunk(uint32_t id)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            auto* plr = RE::PlayerCharacter::GetSingleton()->GetActorRuntimeData().race;
            if (RM->IsVampireLord(plr) && kVampireLord == id)
            {
                return plr;
            }
            else
            {
                return func(id);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for IMenu::IsVampire");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct Papyrus_Actor_EquipItem
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 54784, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0xeb3, 0x0);
        static void thunk(RE::BSScript::Internal::VirtualMachine* a_vm, RE::VMStackID stack, RE::Actor* act, RE::TESForm* frm, float flt, uint8_t a5, char a6)
        {
            if (frm != nullptr && (frm == RE::TESForm::LookupByEditorID("DLC1ClothesVampireRoyalArmor") || frm == RE::TESForm::LookupByEditorID("DLC1ClothesVampireLordArmor")))
            {
                return;
            }
            func(a_vm, stack, act, frm, flt, a5, a6);
        }
        static void post_hook()
        {
            logger::info("Installed hook for Papyrus_Actor::EquipItem");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct Papyrus_Actor_UnequipAll
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 54773, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0, 0xa, 0);
        static void thunk([[maybe_unused]] RE::BSScript::Internal::VirtualMachine* vm, [[maybe_unused]] RE::VMStackID sid, RE::Actor* act)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->IsSupportedLord(act->GetRace()))
            {
                return;
            }
            else
            {
                auto aem = RE::ActorEquipManager::GetSingleton();
                return func(aem, act);
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for Papyrus_Actor::UnequipAll");
        }
        static void install()
        {
            auto base = relocation.address();
            auto jmp = base + offset.offset();
            RelJump* originalJmp = reinterpret_cast<RelJump*>(jmp);
            auto& tramp = SKSE::GetTrampoline();
            auto* originalTramp = tramp.allocate(14);
            Assembly OrignalAssembly{ .loc = (jmp + 5) + originalJmp->relLoc };
            Assembly ThunkAssembly{ .loc = reinterpret_cast<uintptr_t>(&thunk) };
            REL::safe_fill(base, 0x90, 0xF);
            REL::safe_write(reinterpret_cast<uintptr_t>(originalTramp), &OrignalAssembly, sizeof(Assembly));
            func = reinterpret_cast<uintptr_t>(originalTramp);
            REL::safe_write(base, &ThunkAssembly, sizeof(Assembly));
        }
        static inline REL::Relocation<void(RE::ActorEquipManager*, RE::Actor*)> func;
    };

    struct PlayerCharacter_Load3D
    {
        using Target = RE::PlayerCharacter;
        static inline VariantIndex index = VariantIndex(0x6A);
        static inline RE::NiAVObject* thunk(Target* actor, bool bg)
        {
            auto* RM = Managers::RaceManager::GetSingleton();
            auto* niNode = func(actor, bg);
            if (RM->IsSupportedLord(actor->GetActorRuntimeData().race))
            {
                RM->AttachWings(actor);
            }
            else
            {
                RM->DetachWings(actor);
            }
            return niNode;
        }
        static void post_hook()
        {
            logger::info("Installed hook for PlayerCharacter::Load3D");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct Actor_Load3D
    {
        using Target = RE::Character;
        static inline VariantIndex index = VariantIndex(0x6A);
        static inline RE::NiAVObject* thunk(Target* actor, bool bg)
        {
            auto* RM = Managers::RaceManager::GetSingleton();
            auto* niNode = func(actor, bg);
            if (RM->IsSupportedLord(actor->GetActorRuntimeData().race))
            {
                RM->AttachWings(actor);
            }
            else
            {
                RM->DetachWings(actor);
            }
            return niNode;
        }
        static void post_hook()
        {
            logger::info("Installed hook for Actor::Load3D");
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };
    struct Papyrus_Actor_SetRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 54758, 0);
        static inline constexpr REL::VariantOffset offset = REL::VariantOffset(0x0, 0x23, 0x0);
        static void thunk(RE::Actor* a_this, RE::TESRace* a_race, bool a_player)
        {
            auto* RM = MPL::Managers::RaceManager::GetSingleton();
            if (RM->GetOriginalLord()->GetFormID() == a_race->GetFormID())
            {
                return func(a_this, RM->GetLordRace(a_this->GetActorRuntimeData().race), a_player);
            }
            return func(a_this, a_race, a_player);
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };
    struct Papyrus_ActorBase_GetRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 56004, 0);
        static RE::TESRace* thunk(RE::BSScript::Internal::VirtualMachine* vm, RE::VMStackID stackId, const RE::TESNPC* act)
        {
            auto sta = Managers::RaceManager::GetSingleton();
            if (!act) return nullptr;
            auto filtered = sta->Filter(vm, stackId, act->race);
            if (filtered != nullptr)
            {
                return filtered;
            }
            else if (func.get() != nullptr)
            {
                return func(vm, stackId, act);
            }
            else
            {
                return act->race;
            }
        }
        static void post_hook()
        {
            logger::info("Installed Papyrus_ActorBase::GetRace hook");
        }
        static void install()
        {
            auto assembly = reinterpret_cast<Assembly*>(relocation.address());
            if (assembly->opCode == 0xFF && assembly->dism == 0x25)
            {
                logger::info("Found existing hook pointing to {:016X}", assembly->loc);
                func = reinterpret_cast<uintptr_t>(assembly->loc);
            }
            auto overwrite_assembly = Assembly{ .loc = reinterpret_cast<uintptr_t>(&thunk) };
            REL::safe_write(relocation.address(), &overwrite_assembly, sizeof(Assembly));
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct Papyrus_Actor_GetRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 54930, 0);
        static RE::TESRace* thunk(RE::BSScript::Internal::VirtualMachine* vm, RE::VMStackID stackId, const RE::Actor* act)
        {
            auto* sta = MPL::Managers::RaceManager::GetSingleton();
            if (!act) return nullptr;
            auto filtered = sta->Filter(vm, stackId, act->GetActorRuntimeData().race);
            if (filtered != nullptr)
            {
                return filtered;
            }
            else if (func.get() != nullptr)
            {
                return func(vm, stackId, act);
            }
            else
            {
                return act->GetActorRuntimeData().race;
            }
        }
        static void post_hook()
        {
            logger::info("Installed hook for Papyrus_Actor::GetRace");
        }
        static void install()
        {
            auto assembly = reinterpret_cast<Assembly*>(relocation.address());
            if (assembly->opCode == 0xFF && assembly->dism == 0x25)
            {
                logger::info("Found existing hook pointing to {:016X}", assembly->loc);
                func = reinterpret_cast<uintptr_t>(assembly->loc);
            }
            auto overwrite_assembly = Assembly{ .loc = reinterpret_cast<uintptr_t>(&thunk) };
            REL::safe_write(relocation.address(), &overwrite_assembly, sizeof(Assembly));
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    struct TESObjectARMA_IsValidRace
    {
        static inline constexpr REL::VariantID relocation = REL::VariantID(0, 17757, 0);
        static bool thunk(const RE::TESObjectARMA* armor_addon, const RE::TESRace* race)
        {
            auto* sta = MPL::Managers::RaceManager::GetSingleton();
            RE::TESRace* checkRace;
            if (sta->IsSupportedLord(const_cast<RE::TESRace*>(race)))
            {
                checkRace = sta->GetVampireRace(const_cast<RE::TESRace*>(race));
            }
            else
            {
                checkRace = const_cast<RE::TESRace*>(race);
            }
            auto result = armor_addon->IsValidRace(checkRace);

            if (!result && func.address() != 0x0)
            {
                return func(armor_addon, checkRace);
            }
            return result;
        }
        static void post_hook()
        {
            logger::info("Installed hook for TESObjectARMA::IsValidRace");
        }
        static void install()
        {
//Calling convention: JumpThunk
#pragma pack(push, 1)
            struct Assembly
            {
                uint8_t opCode{ 0xFF };
                uint8_t dism{ 0x25 };
                uint32_t disp{ 0x0 };
                uint64_t loc;
            };
#pragma pack(pop)
            auto assembly = reinterpret_cast<Assembly*>(relocation.address());
            if (assembly->opCode == 0xFF && assembly->dism == 0x25)
            {
                logger::info("Found existing hook pointing to {:016X}", assembly->loc);
                func = reinterpret_cast<uintptr_t>(assembly->loc);
            }
            auto overwrite_assembly = Assembly{ .loc = reinterpret_cast<uintptr_t>(&thunk) };
            REL::safe_write(relocation.address(), &overwrite_assembly, sizeof(Assembly));
        }
        static inline REL::Relocation<decltype(thunk)> func;
    };

    void Install()
    {
        stl::install_hook<GetIsRace>();
        stl::install_hook<GetIsRaceAddr>();
        stl::install_hook<GetPcIsRace>();
        stl::install_hook<TESNPC_IsValidHeadpart>();
        stl::install_hook<PlayerChar_IsValidHeadpart>();
        stl::install_hook<RSM_IsValidHeadpart>();
        stl::install_hook<Load3D_TESRace_IsTransformRace>();
        stl::install_hook<FinishLoadGame_TESRace_IsTransformRace>();
        stl::install_hook<SetRace_TESRace_IsTransformRace1>();
        stl::install_hook<SetRace_TESRace_IsTransformRace2>();
        stl::install_hook<OpenMenuHandler_ProcessButton_IsVampireLord>();
        stl::install_hook<FavoritesMenuHandler_ProcessButton_IsVampireLord>();
        stl::install_hook<IMenu_GetFromDOM>();
        stl::install_hook<Papyrus_Actor_EquipItem>();
        stl::install_hook<Actor_Load3D>();
        stl::install_hook<PlayerCharacter_Load3D>();
        stl::install_hook<TESObjectARMA_IsValidRace>();
    }

    void Install_late()
    {
        stl::install_hook<Papyrus_Actor_UnequipAll>();
        stl::install_hook<Papyrus_Actor_SetRace>();
        stl::install_hook<Papyrus_ActorBase_GetRace>();
        stl::install_hook<Papyrus_Actor_GetRace>();
    }
}  // namespace MPL::Hooks
