"""
Name:        esprade_rom.py
Description: MAME's 'esprade' ROM set (ESP Ra.De., World, 1998 4/22 International Ver.), or its Japanese clones
             'espradej' (1998 4/21 Master Ver.) and 'espradejo' (1998 4/14 Master Ver.: their own program chips, the
             rest the parent's) when the environment's ESPRADE_SET says so; their regions as the 68000 and the board
             see them
Version:     0.1.0 (draft)
Created:     26-11-2026

Modelled on DoDonPachi Recomp's tools/ddonpach_rom.py. Files are known by CRC32 + SHA1, not by name, from a folder
or a .zip (merged sets too: each entry is looked at, whatever folder of the .zip it is in).
Regions as ROM_START( esprade ) in MAME's src/mame/atlus/cave.cpp (BSD-3-Clause) has them.

Board: Cave 1st generation, ATC04: one 68000, no Z80; the sound is one YMZ280B, driven by the 68000 itself, so there
is no sound program.
The program is in two chips, each holding every other byte (ROM_LOAD16_BYTE): u42 the words' high bytes, u41 the
low ones. Checked by the reset vectors: that way round the stack is at 110000 and the start at 00595A (the Japanese
sets' 00594E).
"""
import hashlib
import os
import zipfile
import zlib
from pathlib import Path

SETS = ("esprade", "espradej", "espradejo")
SET_NAME = os.environ.get("ESPRADE_SET", "esprade")
if SET_NAME not in SETS:
    raise SystemExit(f"ESPRADE_SET is '{SET_NAME}': it can be " + ", ".join(SETS))

# MAME name -> (crc32, sha1, size)
WORLD_FILES = {
    "u42.int": ("3b510a73", "ab1666eb826cb4a71588d86831dd18a2ef1c2a33", 0x080000),
    "u41.int": ("97c1b649", "37a56b7b9662219a356aee3f4b5cbb774ac4950e", 0x080000),
    "esp_u63.u63": ("2f2fe92c", "9519e365248bcec8419786eabb16fe4aae299af5", 0x400000),
    "esp_u64.u64": ("491a3da4", "53549a2bd3edc7b5e73fb46e1421b156bb0c190f", 0x400000),
    "esp_u65.u65": ("06563efe", "94e72da1f542b4e0525b4b43994242816b43dbdc", 0x400000),
    "esp_u66.u66": ("7bbe4cfc", "e77d0ed7a11b5abca1df8a0eb20ac9360cf79e76", 0x400000),
    "esp_u54.u54": ("e7ca6936", "b7f5ab67071a1d9dd3d2c1cd2304d9cdad68850c", 0x400000),
    "esp_u55.u55": ("f53bd94f", "d0a74fb3d36fe522ef075e5ae44a9980da8abe2f", 0x400000),
    "esp_u52.u52": ("e7abe7b4", "e98da45497e1aaf0d6ab352ec3e43c7438ed792a", 0x400000),
    "esp_u53.u53": ("51a0f391", "8b7355cbad119f4e1add14e5cd5e343ec6706104", 0x400000),
    "esp_u51.u51": ("0b9b875c", "ef05447cd8565ae24bb71db42342724622ad1e3e", 0x400000),
    "esp_u19.u19": ("f54b1cab", "34d70bb5798de85d892c062001d9ac1d6604fd9f", 0x400000),
    "eeprom-esprade.bin": ("315fb546", "7f597107d1610fc286413e0e93c794c80c0c554f", 0x000080),
}
JAPAN_FILES = dict(WORLD_FILES)
del JAPAN_FILES["u42.int"], JAPAN_FILES["u41.int"]
JAPAN_FILES["u42_ver.2"] = ("75d03c42", "1c176185b6f1531752b633a97f705ffa0cfeb5ad", 0x080000)
JAPAN_FILES["u41_ver.2"] = ("734b3ef0", "f584227b85c347d62d5f179445011ce0f607bcfd", 0x080000)
JAPAN_OLD_FILES = dict(WORLD_FILES)
del JAPAN_OLD_FILES["u42.int"], JAPAN_OLD_FILES["u41.int"]
JAPAN_OLD_FILES["u42.bin"] = ("0718c7e5", "c7d1f30bd2ef363cad15b6918f9980312a15809a", 0x080000)
JAPAN_OLD_FILES["u41.bin"] = ("def30539", "957ad0b06f06689ae71393572592f6b8f818603a", 0x080000)
FILES_OF = {"esprade": (WORLD_FILES, "u42.int", "u41.int"), "espradej": (JAPAN_FILES, "u42_ver.2", "u41_ver.2"),
            "espradejo": (JAPAN_OLD_FILES, "u42.bin", "u41.bin")}
ROM_FILES, HIGH_FILE, LOW_FILE = FILES_OF[SET_NAME]
OPTIONAL_FILES = set()

# The 68000 program image: 000000-0FFFFF, no mirrors (work RAM is at 100000)
PROGRAM_AREAS = [(0x000000, 0x100000)]
PROGRAM_SIZE = 0x100000


def read_files(source):
    """[(entry name, bytes)] from a folder or a .zip (every entry, in any of its folders)"""
    source = Path(source)
    if source.is_file() and source.suffix.lower() == ".zip":
        with zipfile.ZipFile(source) as archive:
            return [(entry.filename, archive.read(entry)) for entry in archive.infolist() if not entry.is_dir()]
    return [(path.name, path.read_bytes()) for path in sorted(source.iterdir()) if path.is_file()]


def identify_set(source, set_name=None):
    """({mame_name: bytes}, [report lines]): each file matched by its hashes; a folder's loose files, then its .zips
    for those still missing"""
    files = FILES_OF[set_name or SET_NAME][0]
    by_crc = {crc: name for name, (crc, _, _) in files.items()}
    found, report = {}, []
    sources = [Path(source)]
    if Path(source).is_dir():
        sources += sorted(Path(source).glob("*.zip"))
    for each in sources:
        if set(files) <= set(found):
            break
        for original, data in read_files(each):
            if original.lower().endswith(".zip"):
                continue
            crc = format(zlib.crc32(data) & 0xFFFFFFFF, "08x")
            name = by_crc.get(crc)
            if name and name not in found and files[name][1] == hashlib.sha1(data).hexdigest():
                found[name] = data
                report.append(f"OK      {original:32} = {name}")
    for name in sorted(set(files) - set(found)):
        report.append(f"MISSING {name}")
    return found, report


def load_set(source, set_name=None):
    """identify_set's files; stops when one is missing"""
    set_name = set_name or SET_NAME
    found, _ = identify_set(source, set_name)
    missing = sorted(set(FILES_OF[set_name][0]) - set(found))
    if missing:
        raise SystemExit(f"The '{set_name}' ROM set is incomplete. Missing: " + ", ".join(missing))
    return found


def swap16(data):
    """each 16-bit word's two bytes the other way round"""
    result = bytearray(len(data))
    result[0::2] = data[1::2]
    result[1::2] = data[0::2]
    return bytes(result)


def build_program(rom):
    """maincpu region (1 MB, big endian) as the 68000 sees it at 000000-0FFFFF: ROM_LOAD16_BYTE, the high bytes from
    u42, the low ones from u41 (whichever set's)"""
    for high_name, low_name in (("u42.int", "u41.int"), ("u42_ver.2", "u41_ver.2"), ("u42.bin", "u41.bin")):
        if high_name in rom and low_name in rom:
            high, low = rom[high_name], rom[low_name]
            break
    else:
        raise SystemExit("no program chips (u42, u41) in the set")
    image = bytearray(2 * len(high))
    image[0::2] = high
    image[1::2] = low
    return bytes(image)


def build_sprites(rom):
    """sprites0 region (16 MB): ROM_LOAD32_WORD_SWAP, u63 and u64 into the first 8 MB, u65 and u66 into the second:
    each 32-bit long a word of the first chip then a word of the second, each word byte swapped"""
    region = bytearray(0x1000000)
    for base, first, second in ((0x000000, "esp_u63.u63", "esp_u64.u64"), (0x800000, "esp_u65.u65", "esp_u66.u66")):
        a, b = swap16(rom[first]), swap16(rom[second])
        part = bytearray(len(a) * 2)
        part[0::4], part[1::4], part[2::4], part[3::4] = a[0::2], a[1::2], b[0::2], b[1::2]
        region[base:base + len(part)] = part
    return bytes(region)


def build_layer0(rom):
    """layer 0's tiles: 8 bits a pixel (layout_8x8x8), u54 then u55"""
    return bytes(rom["esp_u54.u54"]) + bytes(rom["esp_u55.u55"])


def build_layer1(rom):
    return bytes(rom["esp_u52.u52"]) + bytes(rom["esp_u53.u53"])


def build_layer2(rom):
    return bytes(rom["esp_u51.u51"])


def build_samples(rom):
    """ymz region (4 MB): the YMZ280B's samples"""
    return bytes(rom["esp_u19.u19"])


def build_eeprom(rom):
    return bytes(rom["eeprom-esprade.bin"])


def check_vectors(program):
    """The reset vectors: the stack in work RAM, the start an even address in the program. [] when right"""
    problems = []
    stack = int.from_bytes(program[0:4], "big")
    start = int.from_bytes(program[4:8], "big")
    if not 0x100000 <= stack <= 0x110000:
        problems.append(f"initial stack pointer {stack:08X} is not in work RAM (100000-10FFFF): wrong byte order?")
    if not 0x8 <= start < PROGRAM_SIZE or start & 1:
        problems.append(f"reset address {start:08X} is not an even address inside the program: wrong byte order?")
    return problems


def canonical_address(address):
    """A 68000 address's offset in the program image, or None when it is not the ROM (24 address lines)"""
    address &= 0xFFFFFF
    return address if address < PROGRAM_SIZE else None


class ProgramMemory:
    """The program ROM as the 68000 sees it, for the disassembler: big endian, 0xFF outside it"""

    def __init__(self, image):
        self.image = image

    def r8(self, address):
        offset = canonical_address(address)
        return self.image[offset] if offset is not None else 0xFF

    def r16(self, address):
        return (self.r8(address) << 8) | self.r8(address + 1)

    def r32(self, address):
        return (self.r16(address) << 16) | self.r16(address + 2)
