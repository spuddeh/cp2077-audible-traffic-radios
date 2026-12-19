// The station a traffic car's radio starts on.

#include "Atr.hpp"
#include <RED4ext/SharedSpinLock.hpp>
#include <random>

namespace atr
{
// --- 11. an even station pick ---
// RadioSystem::GetRandomStation picks a car's station from its matchingStartupRadioStations. The game leans towards
// stations already playing (60%) and, with four playing, takes only those. The hook replaces it: every station on the
// car's list is equally likely, less the ones switched off in the settings. Police stays out, as in the game. PlayRadio
// is the only caller.
//
// Both builds share the layout read here: stations at +0x0 (count +0xc), their shared lock at +0x279, and a station's
// name from its vtable +0x70.
constexpr uint32_t kHashRandomStation = 68099298;
constexpr size_t kStationCount = 0xc;
constexpr size_t kStationsLock = 0x279;
constexpr size_t kStationNameSlot = 0x70;
constexpr uint64_t kPoliceStation = RED4ext::FNV1a64("radio_station_police");

// Compared from +0x5 on: another plugin's hook replaces the first five bytes.
constexpr size_t kPickerBodyAt = 0x5;
constexpr uint8_t kPickerBody25[] = {0x55, 0x56, 0x57, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8B, 0xEC, 0x48, 0x83, 0xEC, 0x40,
                                     0x48, 0x8B, 0xF2, 0x48, 0x8B, 0xF9, 0x48, 0x8D, 0x91, 0x79, 0x02, 0x00, 0x00};
constexpr uint8_t kPickerBody251[] = {0x48, 0x89, 0x4C, 0x24, 0x08, 0x55, 0x53, 0x56, 0x41, 0x54, 0x41, 0x55,
                                      0x41, 0x56, 0x41, 0x57, 0x48, 0x8B, 0xEC, 0x48, 0x83, 0xEC, 0x70, 0x48,
                                      0x8D, 0xB1, 0x79, 0x02, 0x00, 0x00};

struct NameSpan
{
    const uint64_t* begin;
    const uint64_t* end;
};
using RandomStationFn = uint64_t* (*)(uintptr_t aRadioSystem, uint64_t* aOut, const NameSpan* aList);
using StationNameFn = uint64_t* (*)(uintptr_t aStation, uint64_t* aOut);
RandomStationFn g_origRandomStation = nullptr;

// The stations switched off in the settings. The scripts write it; the traffic jobs read it.
std::shared_mutex g_offLock;
std::set<uint64_t> g_off;

void AllowStation(uint64_t aStation, bool aAllowed)
{
    std::unique_lock guard(g_offLock);
    if (aAllowed)
    {
        g_off.erase(aStation);
    }
    else
    {
        g_off.insert(aStation);
    }
}

uint64_t* DetourRandomStation(uintptr_t aRadioSystem, uint64_t* aOut, const NameSpan* aList)
{
    constexpr uint32_t kMost = 128;
    uint64_t candidates[kMost];
    uint32_t count = 0;
    {
        auto& lock = *reinterpret_cast<RED4ext::SharedSpinLock*>(aRadioSystem + kStationsLock);
        std::shared_lock guard(lock);
        std::shared_lock offGuard(g_offLock);
        const auto stations = Read<uintptr_t>(aRadioSystem);
        const auto stationCount = Read<uint32_t>(aRadioSystem + kStationCount);
        for (uint32_t i = 0; i < stationCount && count < kMost; ++i)
        {
            const auto station = Read<uintptr_t>(stations + i * sizeof(uintptr_t));
            uint64_t name = 0;
            reinterpret_cast<StationNameFn>(Read<uintptr_t>(Read<uintptr_t>(station) + kStationNameSlot))(station, &name);
            if (name != kPoliceStation && !g_off.contains(name) && std::find(aList->begin, aList->end, name) != aList->end)
            {
                candidates[count++] = name;
            }
        }
    }
    if (!count)
    {
        // The game answers an empty list with its own "no station".
        const NameSpan none{nullptr, nullptr};
        return g_origRandomStation(aRadioSystem, aOut, &none);
    }
    static thread_local std::minstd_rand random{std::random_device{}()};
    *aOut = candidates[std::uniform_int_distribution<uint32_t>(0, count - 1)(random)];
    return aOut;
}

void HookPicker()
{
    const auto fn = reinterpret_cast<uint8_t*>(ResolveByHash(kHashRandomStation));
    if (!fn || (std::memcmp(fn + kPickerBodyAt, kPickerBody25, sizeof(kPickerBody25)) != 0 &&
                std::memcmp(fn + kPickerBodyAt, kPickerBody251, sizeof(kPickerBody251)) != 0))
    {
        Log("the traffic station picker is not this game build's - the game's own pick stays");
        return;
    }
    Log(g_sdk->hooking->Attach(g_handle, fn, reinterpret_cast<void*>(&DetourRandomStation),
                               reinterpret_cast<void**>(&g_origRandomStation))
            ? "hooked: traffic cars pick evenly from their station lists"
            : "the traffic station picker could not be hooked - the game's own pick stays");
}
} // namespace atr
