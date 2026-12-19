// The two radio-gate patches in the station's silent predicate.

#include "Atr.hpp"

namespace atr
{
// --- 1. traffic-only stations play ---
// RadioStation's silent predicate (0x2a775c on 2.31) holds a station silent in radio mode 1 when every listener
// is a traffic car (listener kind 2). Comparing the kind against 0xFF, which no listener has, lets a traffic
// car count like any other radio.
constexpr uint32_t kHashSilentPredicate = 2590772874;
constexpr uint8_t kPredicatePrologue[] = {0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C};
//   +0xc7  48 8B 08              mov rcx, [rax]            the listener
//   +0xcf  80 B9 2C 01 00 00 02  cmp byte [rcx+0x12c], 2   listener kind == traffic
constexpr size_t kSite = 0xc7;
constexpr uint8_t kExpected[] = {0x48, 0x8B, 0x08, 0x48, 0x85, 0xC9, 0x74, 0x09, 0x80, 0xB9,
                                 0x2C, 0x01, 0x00, 0x00, 0x02, 0x74, 0x11, 0x40, 0x8A, 0xC7};
constexpr size_t kPatchAt = 0xd5;
constexpr uint8_t kPatched[] = {0xFF};

// Game 2.51 compiles the predicate as one block, both rules inside it:
//   +0x16c  80 BA 2C 01 00 00 02  cmp byte [rdx+0x12c], 2   listener kind == traffic
//   +0x173  75 1B                 jne                       any other listener: not silent
//   +0x12c  80 BA 1E 02 00 00 00  cmp byte [rdx+0x21e], 0   station has a player receiver
//   +0x133  0F 94 C0              sete al                   1 = silent
constexpr uint8_t kPredicatePrologue251[] = {0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x74};
constexpr size_t kSite251 = 0x16c;
constexpr uint8_t kExpected251[] = {0x80, 0xBA, 0x2C, 0x01, 0x00, 0x00, 0x02, 0x75, 0x1B,
                                    0x48, 0x83, 0xC0, 0x08, 0x48, 0x3B, 0xC1, 0x75, 0xE6};
constexpr size_t kPatchAt251 = 0x172;
constexpr size_t kModeSite251 = 0x12c;
constexpr uint8_t kModeExpected251[] = {0x80, 0xBA, 0x1E, 0x02, 0x00, 0x00, 0x00, 0x0F, 0x94, 0xC0};
constexpr size_t kModeSeteAt251 = 0x133;

bool WriteBytes(void* aAt, const void* aData, size_t aLen)
{
    DWORD old = 0;
    if (!VirtualProtect(aAt, aLen, PAGE_EXECUTE_READWRITE, &old))
    {
        return false;
    }
    std::memcpy(aAt, aData, aLen);
    VirtualProtect(aAt, aLen, old, &old);
    FlushInstructionCache(GetCurrentProcess(), aAt, aLen);
    return true;
}

// Writes aPatch at fn + aPatchAt when the bytes around it (aExpected, at fn + aSite) are the game's.
void PatchSite(uint8_t* aFn, size_t aSite, const uint8_t* aExpected, size_t aLen, size_t aPatchAt,
               const uint8_t* aPatch, size_t aPatchLen, const char* aDone)
{
    if (std::memcmp(aFn + aSite, aExpected, aLen) == 0)
    {
        Log(WriteBytes(aFn + aPatchAt, aPatch, aPatchLen)
                ? aDone
                : "the patch site could not be made writable - nothing patched");
        return;
    }
    uint8_t already[32];
    std::memcpy(already, aExpected, aLen);
    std::memcpy(already + (aPatchAt - aSite), aPatch, aPatchLen);
    Log(std::memcmp(aFn + aSite, already, aLen) == 0
            ? "the patch is already in place - another copy of this plugin is loaded"
            : "the patch site does not hold the expected bytes - not this game build, nothing patched");
}

void PatchPredicate()
{
    constexpr const char* done = "patched: a station that only traffic cars are tuned to now plays";
    const auto fn = reinterpret_cast<uint8_t*>(ResolveByHash(kHashSilentPredicate));
    if (fn && std::memcmp(fn, kPredicatePrologue, sizeof(kPredicatePrologue)) == 0)
    {
        PatchSite(fn, kSite, kExpected, sizeof(kExpected), kPatchAt, kPatched, sizeof(kPatched), done);
        return;
    }
    if (fn && std::memcmp(fn, kPredicatePrologue251, sizeof(kPredicatePrologue251)) == 0)
    {
        PatchSite(fn, kSite251, kExpected251, sizeof(kExpected251), kPatchAt251, kPatched, sizeof(kPatched), done);
        return;
    }
    Log("the radio station's silent predicate is not this game build's - nothing patched");
}

// --- 2. other radios play while the player's car radio is on ---
// With the player in a car with its radio on, the radio mode is 2, and the same predicate holds silent every
// station no player receiver is tuned to: traffic, world radios and street music. Before 2.51 its mode 2 branch is a cold
// block with no hash, reached through the predicate's own jne at +0xab:
//   +0x00  83 F9 01           cmp ecx, 1
//   +0x03  0F 85 rel32        jne                      (not mode 2)
//   +0x09  40 38 BA 1E 02 00 00  cmp [rdx+0x21e], dil  station has a player receiver
//   +0x10  0F 94 C0           sete al                  1 = silent
// Replacing the sete with xor al, al plays the station as mode 0 does.
constexpr size_t kModeJne = 0xab;  // 0F 85 rel32
constexpr uint8_t kModeCold[] = {0x83, 0xF9, 0x01, 0x0F, 0x85};
constexpr uint8_t kModeColdCmp[] = {0x40, 0x38, 0xBA, 0x1E, 0x02, 0x00, 0x00, 0x0F, 0x94, 0xC0, 0xE9};
constexpr size_t kModeColdCmpAt = 0x09;
constexpr size_t kModeSeteAt = 0x10;
constexpr uint8_t kModeSete[] = {0x0F, 0x94, 0xC0};
constexpr uint8_t kModePlays[] = {0x32, 0xC0, 0x90};  // xor al, al; nop

// The rule's sete, once its bytes are checked: null leaves the setting without effect.
uint8_t* g_modeSete = nullptr;

// Switches the rule while the game runs. The station update can be executing these bytes, so the three go in with one
// locked four-byte write; the fourth byte is written back as it is.
void SetOthersPlay(bool aPlays)
{
    if (!g_modeSete || std::memcmp(g_modeSete, aPlays ? kModePlays : kModeSete, sizeof(kModePlays)) == 0)
    {
        return;
    }
    uint8_t bytes[4];
    std::memcpy(bytes, g_modeSete, sizeof(bytes));
    std::memcpy(bytes, aPlays ? kModePlays : kModeSete, sizeof(kModePlays));
    LONG value = 0;
    std::memcpy(&value, bytes, sizeof(value));
    DWORD old = 0;
    if (!VirtualProtect(g_modeSete, sizeof(bytes), PAGE_EXECUTE_READWRITE, &old))
    {
        Log("the car radio rule could not be made writable - the setting has no effect");
        return;
    }
    InterlockedExchange(reinterpret_cast<volatile LONG*>(g_modeSete), value);
    VirtualProtect(g_modeSete, sizeof(bytes), old, &old);
    FlushInstructionCache(GetCurrentProcess(), g_modeSete, sizeof(bytes));
    Log(aPlays ? "other radios play while the player's car radio is on"
               : "other radios are silent while the player's car radio is on, as in the game");
}

// The rule's sete when it holds either form, whoever wrote it.
void FindModeSete(uint8_t* aAt)
{
    if (std::memcmp(aAt, kModePlays, sizeof(kModePlays)) == 0 || std::memcmp(aAt, kModeSete, sizeof(kModeSete)) == 0)
    {
        g_modeSete = aAt;
    }
}

void PatchCarRadioRule()
{
    const auto fn = reinterpret_cast<uint8_t*>(ResolveByHash(kHashSilentPredicate));
    if (fn && std::memcmp(fn, kPredicatePrologue251, sizeof(kPredicatePrologue251)) == 0)
    {
        PatchSite(fn, kModeSite251, kModeExpected251, sizeof(kModeExpected251), kModeSeteAt251, kModePlays,
                  sizeof(kModePlays), "patched: other radios play while the player's car radio is on");
        if (std::memcmp(fn + kModeSite251, kModeExpected251, kModeSeteAt251 - kModeSite251) == 0)
        {
            FindModeSete(fn + kModeSeteAt251);
        }
        return;
    }
    if (!fn || std::memcmp(fn, kPredicatePrologue, sizeof(kPredicatePrologue)) != 0 || fn[kModeJne] != 0x0F ||
        fn[kModeJne + 1] != 0x85)
    {
        Log("the radio station's car radio rule is not this game build's - nothing patched");
        return;
    }
    int32_t rel = 0;
    std::memcpy(&rel, fn + kModeJne + 2, sizeof(rel));
    const auto cold = fn + kModeJne + 6 + rel;
    if (std::memcmp(cold, kModeCold, sizeof(kModeCold)) != 0 ||
        std::memcmp(cold + kModeColdCmpAt, kModeColdCmp, sizeof(kModeColdCmp)) != 0)
    {
        Log(std::memcmp(cold + kModeSeteAt, kModePlays, sizeof(kModePlays)) == 0
                ? "the car radio rule is already patched - another copy of this plugin is loaded"
                : "the car radio rule does not hold the expected bytes - not this game build, nothing patched");
        return;
    }
    FindModeSete(cold + kModeSeteAt);
    Log(WriteBytes(cold + kModeSeteAt, kModePlays, sizeof(kModePlays))
            ? "patched: other radios play while the player's car radio is on"
            : "the car radio rule could not be made writable - nothing patched");
}
} // namespace atr
