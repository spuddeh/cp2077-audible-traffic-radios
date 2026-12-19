// What the mod's scripts tell the plugin (r6/scripts/AudibleTrafficRadios).

#include "Atr.hpp"

namespace atr
{
// A native taking one value, which it hands to aSet.
template <typename T, void (*aSet)(T)>
void Setter(RED4ext::IScriptable*, RED4ext::CStackFrame* aFrame, void*, const RED4ext::rtti::IType*)
{
    T value{};
    RED4ext::GetParameter(aFrame, &value);
    ++aFrame->code;
    aSet(value);
}

void ATR_SetStation(RED4ext::IScriptable*, RED4ext::CStackFrame* aFrame, void*, const RED4ext::rtti::IType*)
{
    RED4ext::CName station;
    bool allowed = true;
    RED4ext::GetParameter(aFrame, &station);
    RED4ext::GetParameter(aFrame, &allowed);
    ++aFrame->code;
    AllowStation(station, allowed);
}

void ATR_ForgetCars(RED4ext::IScriptable*, RED4ext::CStackFrame* aFrame, void*, const RED4ext::rtti::IType*)
{
    ++aFrame->code;
    ForgetCars();
}

void SetOwnCar(bool aPlays)
{
    g_ownCarPlays = aPlays;
}

void SetVolume(int32_t aDb)
{
    g_volumeDb = static_cast<float>((std::clamp)(aDb, -12, 6));
}

void SetSpread(int32_t aDb)
{
    g_spreadDb = (std::clamp)(aDb, 0, 12);
}

void SetThroughFights(bool aPlays)
{
    g_throughFights = aPlays;
}

void KeepCar(RED4ext::ent::EntityID aCar)
{
    KeepRadio(aCar.hash);
}

void RegisterNatives()
{
    const auto add = [](const char* aName, auto aFn, std::initializer_list<std::pair<const char*, const char*>> aParams)
    {
        const std::string full = std::string("AudibleTrafficRadios.") + aName;
        auto* fn = RED4ext::CGlobalFunction::Create(full.c_str(), aName, aFn);
        fn->flags.isNative = true;
        for (const auto& [type, name] : aParams)
        {
            fn->AddParam(type, name);
        }
        RED4ext::CRTTISystem::Get()->RegisterFunction(fn);
    };
    add("ATR_SetStation", &ATR_SetStation, {{"CName", "station"}, {"Bool", "allowed"}});
    add("ATR_SetVolume", &Setter<int32_t, &SetVolume>, {{"Int32", "db"}});
    add("ATR_SetSpread", &Setter<int32_t, &SetSpread>, {{"Int32", "db"}});
    add("ATR_SetRadioChance", &Setter<int32_t, &SetRadioChance>, {{"Int32", "percent"}});
    add("ATR_SetOthersPlay", &Setter<bool, &SetOthersPlay>, {{"Bool", "plays"}});
    add("ATR_SetThroughFights", &Setter<bool, &SetThroughFights>, {{"Bool", "plays"}});
    add("ATR_SetOwnCar", &Setter<bool, &SetOwnCar>, {{"Bool", "plays"}});
    add("ATR_KeepRadio", &Setter<RED4ext::ent::EntityID, &KeepCar>, {{"entEntityID", "car"}});
    add("ATR_ForgetCars", &ATR_ForgetCars, {});
}
} // namespace atr
