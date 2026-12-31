// Modkit limit adjuster 2.0 - GTA V Legacy (x64)
// Rewritten from Chiheb-Bacha/ModkitLimitAdjusterEnhanced (GPL-3.0). This
// modified version, made in December 2026, is also GPL-3.0. See LICENSE.txt.
#include "asi_core.h"
using namespace core;

const char* const kName = "Modkit limit adjuster 2.0";
const wchar_t* const kIni = L"ModkitLimitAdjuster.ini";
const wchar_t* const kLogFile = L"ModkitLimitAdjuster.log";

namespace {

// Kit numbers are 16-bit and 65535 means "no kit". A limit of 65536 would be read as 0 by the
// game's comparisons, which would then reject every kit.
constexpr int kMaximum = 65535;
constexpr int kReferences = 5;
uint32_t g_size;

struct Place { const char* pattern; int offset; };
const Place kLimits[] = {
    {"B8 ? ? ? ? 66 3B F0 73 0E 48 8D 0D", 1},
    {"41 B8 ? ? ? ? 66 41 3B C0 73 0E 48 8D 0D", 2},
    {"B9 ? ? ? ? 66 3B D1 73 0A 8B C2 0F B7 84 56", 1},
    {"B9 ? ? ? ? 66 39 4B 2A 73 0C 0F B7 43 2A 0F B7 84 46", 1},
    {"41 81 F8 ? ? ? ? 7C EA 0F B7 C1", 3},
    {"48 8D 3D ? ? ? ? B9 ? ? ? ? 0F B7 C0", 8},
};
// movzx eax, word ptr [imagebase + index*2 + table]
const Place kIndexed[] = {
    {"B9 ? ? ? ? 66 3B D1 73 0A 8B C2 0F B7 84 56", 16},
    {"B9 ? ? ? ? 66 39 4B 2A 73 0C 0F B7 43 2A 0F B7 84 46", 19},
};

}  // namespace

void ReadSettings() {
    g_size = Setting(L"MODKIT_SETTINGS", L"MODKITARRAY_SIZE", kMaximum, 1024, kMaximum);
}

bool TryPatch(bool lastTry) {
    const std::vector<Range> code = CodeRanges();
    uint8_t* limits[6];
    for (int i = 0; i < 6; ++i)
        if (!(limits[i] = FindOne(code, kLimits[i].pattern, kLimits[i].offset, lastTry))) return false;

    uint8_t* table = RipTarget(limits[5] - 5);
    const uint32_t vanilla = Read<uint32_t>(limits[5]);
    bool same = InGame(table, vanilla * 2) && vanilla >= 256 && vanilla <= kMaximum;
    for (uint8_t* at : limits) same = same && Read<uint32_t>(at) == vanilla;
    uint8_t* indexed[2];
    for (int i = 0; i < 2; ++i) {
        indexed[i] = FindOne(code, kIndexed[i].pattern, kIndexed[i].offset, lastTry);
        same = same && indexed[i] && Read<int32_t>(indexed[i]) == table - Base();
    }
    if (!same) {
        Log("SKIPPED: the code was already changed. Is another modkit limit mod installed?");
        return true;
    }
    if (g_size <= vanilla) {
        Log("Nothing to do: the game already allows %u kits", vanilla);
        return true;
    }

    // One function reads the table without checking the limit, so it always has room for every
    // possible number, filled with "no kit".
    uint8_t* fresh = AllocNear(65536 * 2);
    if (!fresh) return true;
    Patch patch;
    const int refs = RelocateTable(code, table, 1, fresh, patch);
    if (refs < kReferences) {
        Log("SKIPPED: only %d references to the table (%d expected)", refs, kReferences);
        return true;
    }
    memset(fresh, 0xFF, 65536 * 2);
    memcpy(fresh, table, vanilla * 2);
    for (uint8_t* at : indexed) patch.Set(at, (int32_t)(fresh - Base()));
    for (uint8_t* at : limits) patch.Set(at, (int32_t)g_size);
    if (patch.Commit()) Log("OK: modkit limit %u -> %u (%d references)", vanilla, g_size, refs + 2);
    return true;
}
