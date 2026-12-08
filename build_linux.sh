#!/bin/sh
# Linux build of the NSD.Lib driver (the .bin files nsc links into an NSF). Replaces src/nsd + src/rom MAKEFILEs
# (those are Windows batch based). Usage: ./build_linux.sh [variant ...]   (default: nsd nsd_all2)
# Variants and their -D flags are the same as in include/makefile.mk.
cd "$(dirname "$0")" || exit 1
mkdir -p bin lib build
FILES="nsd_init nsd_set_dpcm nsd_main nsd_main_bgm nsd_main_se nsd_play_bgm nsd_stop_bgm nsd_pause_bgm nsd_resume_bgm nsd_set_master_volume nsd_save nsd_load nsd_play_se nsd_stop_se nsd_sequence nsd_envelope nsd_snd nsd_math nsd_work nsd_irq"
defs_of() {
  case "$1" in
    nsd)       echo "" ;;
    nsd_pal)   echo "-D PAL" ;;
    nsd_fds)   echo "-D FDS" ;;
    nsd_vrc6)  echo "-D VRC6" ;;
    nsd_vrc7)  echo "-D VRC7" ;;
    nsd_mmc5)  echo "-D MMC5" ;;
    nsd_n163)  echo "-D N163" ;;
    nsd_s5b)   echo "-D PSG" ;;
    nsd_all)   echo "-D VRC6 -D VRC7 -D MMC5 -D N163 -D PSG -D NULL -D DPCMBank" ;;
    nsd_f4a)   echo "-D F4A" ;;
    nsd_all2_f4a) echo "-D FDS -D VRC6 -D VRC7 -D MMC5 -D N163 -D PSG -D F4A -D NULL -D DPCMBank" ;;
    nsd_vrc6_f4a) echo "-D VRC6 -D F4A" ;;
    nsd_all2)  echo "-D FDS -D VRC6 -D VRC7 -D MMC5 -D N163 -D PSG -D NULL -D DPCMBank" ;;
    *) echo "unknown variant $1" >&2; return 1 ;;
  esac
}
cfg_of() { case "$1" in nsd_all|nsd_all2|nsd_all2_f4a) echo all.cfg ;; *) echo default.cfg ;; esac; }
[ $# -eq 0 ] && set -- nsd nsd_all2
for v in "$@"; do
  d=$(defs_of "$v") || exit 1
  b=build/$v; rm -rf "$b"; mkdir -p "$b"
  for f in $FILES; do ca65 -t none -I include $d --listing "$b/$f.lst" -g -o "$b/$f.o" src/nsd/$f.s || exit 1; done
  rm -f "lib/$v.lib"; ar65 a "lib/$v.lib" $(for f in $FILES; do echo "$b/$f.o"; done) || exit 1
  ca65 -t none -I include $d -g -o "$b/crt0.o" src/rom/crt0.s || exit 1
  ld65 -C "src/rom/$(cfg_of "$v")" -L lib -m "$b/$v.map" -o "bin/$v.bin" "$b/crt0.o" "lib/$v.lib" || exit 1
  echo "built bin/$v.bin ($(wc -c < bin/$v.bin) bytes)"
done
