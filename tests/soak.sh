#!/bin/sh
# Name:        soak.sh
# Description: hands-off testing (DoDonPachi Recomp's, for ESP Ra.De.): the test tools built with AddressSanitizer
#              and UBSan (a bad read or write, or undefined behaviour, stops a run at its line, even where the program
#              would have gone on), then run: the options menu's entries (tests/menu_check), the side panels
#              drawn through a game (tests/panels_shot: classic and gadgets), the game played through, its slowdown frame by frame against the last run's (tests/slowdown_check), and the game
#              against MAME's 68000 (tools/cref/cref_timed: one player kept from harm, one losing lives and
#              continuing, two players), every game frame's VBLANK and board the same. The port's
#              replays, training and HQ music aren't made for ESP Ra.De. yet: their checks come with them. A line a
#              check at the end, PASS, FAIL or SKIP; its exit code 0 when none failed
# Version:     0.1.0
# Created:     03-12-2026
#
# license:BSD-3-Clause
#
# Run it in WSL or Linux (gcc, SDL2's development files: or SDL2_INCLUDE and SDL2_LIB set), from anywhere, with the
# ROM set in rom/ (esprade.zip, or esprade_merged.zip) and the decompiled program in src/ (python tools/decompile.py):
#     sh tests/soak.sh             everything: about 25 minutes after its first build (that one longer)
# The mame check needs g++ and Python 3 as well (tools/cref/build.sh).
#     QUICK=1 sh tests/soak.sh     a few minutes
#     ONLY="menu" sh tests/soak.sh    those checks alone (menu, panels, slowdown, mame)
# Its own build is in tests/bin/soak (objects built again when their .c or a header changes); what each check printed
# in tests/bin/soak/logs; the last run's slowdown in tests/bin/soak/baseline (deleted, the next run makes it again:
# after a change that is meant to change the game).
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT="$ROOT/tests/bin/soak"
OBJ="$OUT/obj"
LOGS="$OUT/logs"
BASE="$OUT/baseline"
ROM="$ROOT/rom/esprade.zip"
[ -f "$ROM" ] || ROM="$ROOT/rom/esprade_merged.zip"
CHDR="$ROOT/runtime/port/third_party/libchdr"
SDL_INC=${SDL2_INCLUDE:-$(sdl2-config --cflags 2>/dev/null | sed 's/-I//;s/ .*//')}
SDL_LIB=${SDL2_LIB:-$(sdl2-config --libs 2>/dev/null || echo -lSDL2)}
# (not alignment: the 68000 reads and writes its longs at any even address, and the translated program does so on
# the PC, as x86 and ARM64 allow)
SAN="-fsanitize=address,undefined -fno-sanitize=alignment -fno-sanitize-recover=undefined -fno-omit-frame-pointer -g"
CFLAGS="-std=gnu11 -O1 -w -fno-strict-aliasing $SAN -I$ROOT/include -I$ROOT/runtime/include -I$ROOT/runtime/src \
-I$ROOT/src -I$ROOT/ports/sdl2 -I$ROOT/runtime/port -I$CHDR/include -I$SDL_INC \
-DCAVE_PORT_FOLDER=\"ESPRaDe\" -DCAVE_PORT_STEM=\"esprade\""
# (detect_stack_use_after_return off: newer sanitizers turn it on, moving locals off the stack, where the save states
# find the game task's stack by a local's address)
export ASAN_OPTIONS=detect_leaks=0:detect_stack_use_after_return=0 UBSAN_OPTIONS=print_stacktrace=1
if [ -n "${QUICK:-}" ]; then
	SLOWDOWN_FRAMES=18000; MAME_FRAMES=18000; MAME_LONG=18000; PANELS_FRAMES=9000
else
	SLOWDOWN_FRAMES=150000; MAME_FRAMES=120000; MAME_LONG=300000; PANELS_FRAMES=60000
fi
mkdir -p "$OBJ" "$LOGS" "$BASE" "$OUT/runs"
SUMMARY="$OUT/summary.txt"
: > "$SUMMARY"
FAILED=0
began=$(date +%s)

# a check's line: "PASS name what", "FAIL ...", "SKIP ..."
result()
{
	printf '%-5s %-22s %s\n' "$1" "$2" "$3" | tee -a "$SUMMARY"
	[ "$1" = FAIL ] && FAILED=$((FAILED + 1))
	return 0
}

# ---- the build ----

echo "soak: building with the sanitizers (the first time: several minutes)"
# (a header changed since the last build: every object again, as the .c files don't say which they read)
STAMP="$OBJ/.stamp"
[ "$(cat "$OBJ/.flags" 2>/dev/null)" = "$SAN" ] || { rm -f "$OBJ"/*.o; printf '%s\n' "$SAN" > "$OBJ/.flags"; }
if [ -f "$STAMP" ] && [ -n "$(find "$ROOT/runtime" "$ROOT/include" "$ROOT/ports/sdl2" "$ROOT/src" -name '*.h' \
		-newer "$STAMP" 2>/dev/null | head -n 1)" ]; then
	rm -f "$OBJ"/*.o
fi
JPN="$ROOT/src_jpn"
[ -f "$JPN/jpn_names.h" ] && CFLAGS="$CFLAGS -DDONPACHI_JAPAN_PROGRAM"
build_ok=1
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 2)}
: > "$LOGS/build.log"
# the sources in 'list' (a line each: source, then its object) not built since they changed: built, JOBS at once
# (each object written under another name first: a build stopped part way leaves none half made)
compile_list()    # flags
{
	while read -r src obj; do
		[ "$obj" -nt "$src" ] || printf '%s\n%s\n' "$src" "$obj"
	done < "$OUT/list.txt" | SOAK_FLAGS="$1" SOAK_LOG="$LOGS/build.log" xargs -r -n 2 -P "$JOBS" sh -c \
		'gcc $SOAK_FLAGS -c "$0" -o "$1.part" 2>> "$SOAK_LOG" && mv "$1.part" "$1" || echo "  could not build $0"' \
		| tee -a "$LOGS/build.log"
	grep -q 'could not build' "$LOGS/build.log" && build_ok=0
	return 0
}
objects()    # the objects of list.txt, in a line
{
	while read -r src obj; do printf ' %s' "$obj"; done < "$OUT/list.txt"
}
: > "$OUT/list.txt"
for f in "$ROOT"/runtime/src/*.c "$ROOT"/runtime/src/boards/*.c "$ROOT"/src/*.c "$ROOT"/src/*/*.c; do
	[ -f "$f" ] && echo "$f $OBJ/$(echo "$f" | sed "s|$ROOT/||;s|/|_|g;s|\.c$|.o|")" >> "$OUT/list.txt"
done
compile_list "$CFLAGS"
GAME=$(objects)
if [ -f "$JPN/jpn_names.h" ]; then
	: > "$OUT/list.txt"
	for f in "$JPN"/*.c "$JPN"/*/*.c; do
		[ -f "$f" ] && echo "$f $OBJ/$(echo "$f" | sed "s|$ROOT/||;s|/|_|g;s|\.c$|.o|")" >> "$OUT/list.txt"
	done
	compile_list "-std=gnu11 -O1 -w -fno-strict-aliasing $SAN -I$ROOT/include -I$ROOT/runtime/include -I$JPN \
-include $JPN/jpn_names.h"
	GAME="$GAME $(objects)"
fi
# the port's parts the menu uses (later.c: the parts not made for ESP Ra.De. yet, as nothing)
: > "$OUT/list.txt"
for f in ports/sdl2/menu.c ports/sdl2/settings.c ports/sdl2/later.c ports/sdl2/pads.c ports/sdl2/replay.c \
		ports/sdl2/hiscore.c ports/sdl2/ui_sound.c ports/sdl2/crash_log.c runtime/port/scaler.c runtime/port/updater.c \
		runtime/port/paths.c runtime/port/file_save.c ports/sdl2/widgets.c ports/sdl2/gadgets.c \
		runtime/port/gadget_canvas.c ports/sdl2/hitbox.c ports/sdl2/own_cheats.c ports/sdl2/game_watch.c \
		ports/sdl2/achievements.c ports/sdl2/stats.c ports/sdl2/training.c; do
	echo "$ROOT/$f $OBJ/$(echo "$f" | sed 's|/|_|g;s|\.c$|.o|')" >> "$OUT/list.txt"
done
compile_list "$CFLAGS"
PORT=$(objects)
link()    # tool, its objects
{
	gcc $CFLAGS "$ROOT/tests/$1.c" $2 $SDL_LIB -lm -lpthread -o "$OUT/$1" 2>> "$LOGS/build.log" \
		|| { echo "  could not link $1"; build_ok=0; }
}
link menu_check "$GAME $PORT"
link panels_shot "$GAME $OBJ/ports_sdl2_gadgets.o $OBJ/runtime_port_gadget_canvas.o"    # (widgets.c built in)
link slowdown_check "$GAME"
touch "$STAMP"
if [ "$build_ok" = 0 ]; then
	result FAIL build "see tests/bin/soak/logs/build.log"
	echo "soak: $FAILED FAILED"
	exit 1
fi
result PASS build "the tools with AddressSanitizer and UBSan"

# ---- the checks (each run in tests/bin/soak/run: what they write stays there) ----

mkdir -p "$OUT/run" && cd "$OUT/run" || exit 1
# a tool run: its output in logs/NAME.log; its exit code back
run()    # its log's name, then the command
{
	log_name=$1
	shift
	"$@" > "$LOGS/$log_name.log" 2>&1
}
# a check asked for (ONLY: its name in it; or every one)
wanted()
{
	[ -z "${ONLY:-}" ] && return 0
	case " $ONLY " in *" $1 "*) return 0 ;; esac
	return 1
}
# a failed check's last lines, to see why at once
why()
{
	tail -n 12 "$LOGS/$1.log" | sed 's/^/        /'
}

# the menu
if ! wanted menu; then
	:
elif run menu env MENU_CHECK_INI="$OUT/menu_check.ini" "$OUT/menu_check" "$ROM"; then
	result PASS menu "$(tail -n 1 "$LOGS/menu.log")"
else
	result FAIL menu "$(grep -c '^FAIL' "$LOGS/menu.log") problems (logs/menu.log)"
	why menu
fi

# the side panels: drawn through a game (classic, then gadgets at 2 pixels a unit), three widths each, their
# pictures left in tests/bin/soak/run (panels_*.ppm, gadgets_*.ppm)
if ! wanted panels; then
	:
elif run panels env ESPPLAY=1 ROM="$ROM" "$OUT/panels_shot" "$PANELS_FRAMES" 3000 \
		&& run panels_gadgets env ESPPLAY=1 GADGETS=2 ROM="$ROM" "$OUT/panels_shot" "$PANELS_FRAMES" 3000; then
	result PASS panels "$PANELS_FRAMES VBLANKs drawn, classic and gadgets, 3 widths (pictures in tests/bin/soak/run)"
else
	result FAIL panels "logs/panels.log, logs/panels_gadgets.log"
	why panels
	why panels_gadgets
fi

# the slowdown: each game frame's VBLANK and the board's state, against the last run's (player 1 kept from harm)
if ! wanted slowdown; then
	:
elif run slowdown env INVINCIBLE=1 "$OUT/slowdown_check" "$SLOWDOWN_FRAMES" "$ROM"; then
	known="$BASE/slowdown_$SLOWDOWN_FRAMES.txt"
	if [ ! -f "$known" ]; then
		cp slowdown_waits.txt "$known"
		result PASS slowdown "$(tail -n 1 "$LOGS/slowdown.log") (the first run: kept to compare with)"
	elif cmp -s slowdown_waits.txt "$known"; then
		result PASS slowdown "$(tail -n 1 "$LOGS/slowdown.log"), every frame as the last run's"
	else
		first=$(cmp slowdown_waits.txt "$known" | sed 's/.*line //')
		result FAIL slowdown "not as the last run's from line $first of slowdown_waits.txt (game frame, VBLANK, state)"
	fi
else
	result FAIL slowdown "logs/slowdown.log"
	why slowdown
fi
# the game against MAME's 68000: the same inputs (tests/player.h), every game frame's VBLANK and the board's state
# compared (tests/slowdown_compare.py): player 1 kept from harm (the long run), losing lives and continuing, and two
# players (TWO=1)
if wanted mame; then
	if ! sh "$ROOT/tools/cref/build.sh" > "$LOGS/cref_build.log" 2>&1; then
		result FAIL mame "tools/cref/build.sh could not build cref_timed (logs/cref_build.log)"
	else
		for run in "kept-from-harm INVINCIBLE=1 $MAME_LONG" "lives-lost NONE=1 $MAME_FRAMES" "two-players TWO=1 $MAME_FRAMES"; do
			set -- $run
			mkdir -p "$OUT/mame_$1" && cd "$OUT/mame_$1" || exit 1
			if run "mame_$1" env "$2" "$ROOT/tests/bin/cref_timed" --rom "$ROM" --frames "$3" --play \
					--waits mame_waits.txt \
					&& run "port_$1" env "$2" "$OUT/slowdown_check" "$3" "$ROM" \
					&& python3 "$ROOT/tests/slowdown_compare.py" mame_waits.txt slowdown_waits.txt > "$LOGS/compare_$1.log" 2>&1 \
					&& grep -q 'agree at every frame' "$LOGS/compare_$1.log"; then
				result PASS "mame, $1" "$3 VBLANKs: $(head -n 1 "$LOGS/compare_$1.log" | sed 's/.*the same in every way: //') game frames the same"
			else
				result FAIL "mame, $1" "$(grep -h 'first difference' "$LOGS/compare_$1.log" 2>/dev/null || echo "logs/mame_$1.log, logs/port_$1.log")"
			fi
		done
	fi
fi

minutes=$(( ($(date +%s) - began + 59) / 60 ))
if [ "$FAILED" = 0 ]; then
	echo "soak: all passed ($minutes min)" | tee -a "$SUMMARY"
else
	echo "soak: $FAILED FAILED ($minutes min; logs in tests/bin/soak/logs)" | tee -a "$SUMMARY"
fi
[ "$FAILED" = 0 ]
