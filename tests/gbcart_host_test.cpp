// Host harness: prove that a 1 MiB Gen-1 cart (Red) serves bank 44 bytes
// faithfully — zeros as zeros — so Stadium's GB-Tower copy verification
// (D_8120DD80: bank 44 -> s1=0x1F51, s2=0x0000) can match.
//
// Mirrors the real Transfer Pak protocol used by the game
// (osGbpakInit / osGbpakPower / func_812001E4 / osGbpakReadWrite):
//   raw accessory regs: 0x8000 enable (0x84 on / 0xFE off), 0xA000 pak bank,
//                       0xB000 cart power
//   cart window:        accessory 0xC000|gb_addr with address_bank = gb>>14
#include "librecomp/gbcart.hpp"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

namespace fs = std::filesystem;
using namespace librecomp::gbcart;

static std::vector<uint8_t> slurp(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
}

// Raw accessory register write (0x8000 / 0xA000 / 0xB000 space), mirrored.
static void wr_reg(int port, uint16_t acc_addr, uint8_t v) {
    uint8_t blk[block_size];
    std::memset(blk, v, sizeof(blk));
    write_block(port, static_cast<uint16_t>(acc_addr >> 5), blk);
}

// GB cart register write through the window (e.g. MBC bank select 0x2000).
static void wr_gb(int port, uint16_t gb_addr, uint8_t v) {
    wr_reg(port, 0xA000, static_cast<uint8_t>((gb_addr >> 14) & 3));
    uint8_t blk[block_size];
    std::memset(blk, v, sizeof(blk));
    write_block(port, static_cast<uint16_t>(((gb_addr | 0xC000) >> 5) & 0xFFFF), blk);
}

static void rd_gb(int port, uint16_t gb_addr, uint8_t* out) {
    wr_reg(port, 0xA000, static_cast<uint8_t>((gb_addr >> 14) & 3));
    read_block(port, static_cast<uint16_t>(((gb_addr | 0xC000) >> 5) & 0xFFFF), out);
}

static void select_bank(int port, int bank, bool mbc5) {
    wr_gb(port, 0x2000, static_cast<uint8_t>(bank & 0xFF));
    // 0x3000 is the MBC5 high bank bit. On MBC1/MBC3 it aliases the low bank
    // register, so writing it there would clobber the low bits just set.
    if (mbc5) {
        wr_gb(port, 0x3000, static_cast<uint8_t>((bank >> 8) & 0x01));
    }
}

static uint32_t sum16(const std::vector<uint8_t>& r, size_t off, size_t len) {
    uint32_t s = 0;
    for (size_t i = 0; i < len && off + i < r.size(); i++) s += r[off + i];
    return s & 0xFFFF;
}

int main(int argc, char** argv) {
    const fs::path rom = argc > 1 ? argv[1] : "red.gb";
    const auto raw = slurp(rom);
    if (raw.size() != 0x100000) {
        std::printf("ROM inesperada: %zu bytes\n", raw.size());
        return 2;
    }
    set_cart(0, rom, fs::path{});
    if (!has_pak(0)) {
        std::printf("cart nao montado\n");
        return 2;
    }

    // Sequencia real do jogo: osGbpakInit (0xFE depois 0x84 no 0x8000),
    // osGbpakPower (0xB000 = 1).
    wr_reg(0, 0x8000, 0xFE);
    wr_reg(0, 0x8000, 0x84);
    wr_reg(0, 0xB000, 0x01);

    const uint8_t cart_type = raw[0x147];
    const bool mbc5 = cart_type >= 0x19 && cart_type <= 0x1E;
    std::printf("cart type=0x%02X mbc5=%d\n", cart_type, mbc5 ? 1 : 0);

    int fails = 0;
    for (int bank : {1, 43, 44, 45, 63}) {
        select_bank(0, bank, mbc5);
        const size_t off = static_cast<size_t>(bank) * 0x4000;
        uint32_t s1 = 0, s2 = 0, diffs = 0;
        uint8_t blk[block_size];
        for (uint32_t a = 0; a < 0x4000; a += block_size) {
            rd_gb(0, static_cast<uint16_t>(0x4000 + a), blk);
            for (int i = 0; i < block_size; i++) {
                const uint8_t want = raw[off + a + i];
                if (blk[i] != want) diffs++;
                if (a + i < 0x2000) s1 += blk[i]; else s2 += blk[i];
            }
        }
        const uint32_t e1 = sum16(raw, off, 0x2000);
        const uint32_t e2 = sum16(raw, off + 0x2000, 0x2000);
        s1 &= 0xFFFF; s2 &= 0xFFFF;
        const bool ok = (diffs == 0) && (s1 == e1) && (s2 == e2);
        std::printf("bank %2d: s1=0x%04X (esperado 0x%04X)  s2=0x%04X (esperado 0x%04X)  diffs=%u  %s\n",
                    bank, s1, e1, s2, e2, diffs, ok ? "OK" : "FALHOU");
        if (!ok) fails++;
    }
    std::printf("\n%s\n", fails == 0 ? "TODOS OS BANCOS OK" : "HA BANCOS DIVERGENTES");
    return fails == 0 ? 0 : 1;
}
