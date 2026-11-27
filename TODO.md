# ESP Ra.De. Recomp: the plan

## Next

- [x] The board, from MAME's source (src/mame/atlus/cave.cpp, sprite013.cpp; 26-11-2026): esprade_map is
      DoDonPachi's but for layer 2, a whole layer; all three layers 8 bits a pixel (layout_8x8x8); the sprites the
      013's zooming format (set_alt_format(false)), 8 bits a pixel (layout_sprites_8bpp), granularity 256; the VBLANK's
      interrupt 2,000 us before the frame's end (init_esprade: m_time_vblank_irq = 2000; DoDonPachi's 90); a
      YMZ280B at 16.9344 MHz; the coin a 6-frame pulse (PORT_IMPULSE(6))
- [x] The ROM set read, all three versions (`tools/esprade_rom.py`): esprade (World, 1998 4/22), espradej (Japan,
      4/21) and espradejo (Japan, 4/14); the program's chips interleaved, checked by the reset vectors (stack 110000,
      start 00595A; the Japanese 00594E); the sprites as ROM_LOAD32_WORD_SWAP
- [x] The translator's profile (`tools/game_profile.py`): the memory map, the frame wait (04F37C, as DonPachi's:
      "addq.b #1, $1011f9.l; tst.w $100f04.l; beq"), the program still carrying DonPachi's version string
- [ ] The translation: DoDonPachi Recomp's `tools/call_tables.py` carried over (its addresses found in ESP Ra.De. by
      `tools/match_code.py`: 17 to 24 of DoDonPachi's ~30 found at once, the rest by reading the code), until
      `python tools/decompile.py --check` is clean. Without it: 95 routines found, 6 problems (jumps through tables
      at 00092C, 045E76, 065AB0; stacks at 005370, 045768, 047410)
- [ ] Cave68kSDK: ESP Ra.De.'s board description (src/boards/esprade.c); 32-bit word-swapped ROM loads; three
      8-bit layers; the 013's zooming sprites, 8 bits a pixel
- [ ] It boots (a test tool, as DoDonPachi Recomp's tests/boot.c); then checked frame by frame against MAME's 68000
      (tools/cref), the slowdown with it
- [ ] The window port, from DoDonPachi Recomp's (with the SDK's port kit)
- [ ] The Japanese versions
