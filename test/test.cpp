#define TEST_IMAGE
#include "../src/ModkitLimitAdjuster.cpp"
#include "image.h"
int main(int, char** a) {
    Prepare();
    uint8_t* g = LoadImageCopy(a[1], strtoull(a[2], nullptr, 16));
    uint16_t old[1024];
    memcpy(old, g + 0x24E4C40, sizeof old);
    g_size = kMaximum;
    Check(TryPatch(true), "patched");
    auto* table = (uint16_t*)RipTarget(g + 0x65711B + 3);
    Check((uint8_t*)table != g + 0x24E4C40 && !memcmp(table, old, sizeof old) && table[1024] == 0xFFFF && table[65535] == 0xFFFF, "table moved with its contents");
    // Stores a kit in the first free number and returns the number: the real function of the game.
    auto add = Fn<uint16_t (*)(int, uint16_t)>(0x624BE0);
    int wrong = 0, last = 0;
    for (int i = 0; i < 5000; ++i) { last = add(0, 7); wrong += last == 0xFFFF; }
    Check(!wrong && last > 5000 && table[last] == 7, "5000 more kits");
    while (add(0, 7) != 0xFFFF) ++last;
    Check(last == 65534 && table[65534] == 7 && table[65535] == 0xFFFF, "full exactly at 65535 kits");
    // cmp of the game: "mov eax, limit / cmp si, ax / jae reject". The low 16 bits must not be 0.
    for (int i = 0; i < 6; ++i) Check((Read<uint32_t>(FindOne(CodeRanges(), kLimits[i].pattern, kLimits[i].offset, true)) & 0xFFFF) == 65535, "16-bit limit");
    for (uintptr_t at : {0x5D71C6, 0x5D71E8}) Check(g + Read<int32_t>(g + at) == (uint8_t*)table, "indexed reference");
    // The game empties the table. Its function goes on starting other things: it ends here instead.
    const uint8_t end[] = {0x48,0x83,0xC4,0x40, 0x5F, 0xC3};
    memcpy(g + 0x657154, end, sizeof end);
    Fn<void (*)()>(0x65710C)();
    int left = 0;
    for (int i = 0; i < 65536; ++i) left += table[i] != 0xFFFF;
    Check(!left, "emptied by the game");
    Check(!memcmp(old, g + 0x24E4C40, sizeof old), "the old table is not used");
    TryPatch(true);
    Check((uint16_t*)RipTarget(g + 0x65711B + 3) == table, "second time does nothing");
    ShowLog();
    return Finish();
}
