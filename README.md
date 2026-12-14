# NSD.Lib – NES Sound Driver & Library

**NSD.Lib** is a sound driver and music library for the Nintendo Entertainment System (NES / Famicom).  
It supports both **NES game development** and **chip­tune / NSF music production**.

> **About this fork / このフォークについて**
>
> This is a fork of [Shaw02/nsdlib](https://github.com/Shaw02/nsdlib) (branch `develop`) that adds the **F4A** channel
> (Famicom 4bit ADPCM, a fictional expansion chip) to the sound driver and to the MML compiler `nsc`.
> これは [Shaw02/nsdlib](https://github.com/Shaw02/nsdlib)(`develop` ブランチ)のフォークで、サウンドドライバと MML コンパイラ `nsc` に、
> **F4A**(Famicom 4bit ADPCM、架空の拡張音源)のチャンネルを足したものです。

---

## F4A (this fork) / F4A(このフォーク)

### English

- **F4A channel**: an ADPCM track written in the style of the FMP v4 ADPCM part. Samples are chosen with `@n`, notes set the pitch (o5 = the original speed of the sample), `v0-15` is the volume, `Pan 0-3` is the pan.
- **`F4A{ ... }` block**: names the PVI file (the sample bank) and binds sample numbers to PVI entries. FMP-style `A` / `E` lines are also accepted.
- **Drivers**: `nsd_f4a` (F4A only), `nsd_vrc6_f4a` (with VRC6), `nsd_all2_f4a` (all chips, with bank switching). Select one with `#Code "nsd_f4a.bin"`.
- **NSFP output**: `nsc -N -FPout.nsfp song.mml` writes an NSFP (NSF + PVI in one file). Without `-FP` you get an NSF, and the PVI must sit next to it with the same name.
- **Build (Linux)**: `./build_linux.sh nsd_f4a` builds the driver, `make -C src/nsc` builds `nsc`. CI builds both for Linux and Windows.
- **Not supported on the F4A track**: loops of a sample, release, LFO, pitch bend, software envelope. Assembly output (`-A`) is not supported for F4A.
- **Documents** (MML syntax and behaviour, chip spec, sample tool) are in the parent repository:
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A) (`doc/F4A_MML_MANUAL.md`, `doc/F4A_CHIP_SPEC.md`, F4A Studio).
- A sample MML is in `sample/f4a/f4a_test.mml`.

### 日本語

- **F4A チャンネル**: FMP v4 の ADPCM パートの書き方に合わせた ADPCM のトラックです。`@n` でサンプルを選び、音符で音程を決めます(o5 = サンプルの元の速さ)。`v0〜15` が音量、`Pan 0〜3` がパンです。
- **`F4A{ ... }` ブロック**: PVI ファイル(サンプルのバンク)を指定し、サンプル番号と PVI の番号を結びつけます。FMP 形式の `A` 行 / `E` 行も書けます。
- **ドライバ**: `nsd_f4a`(F4A だけ)、`nsd_vrc6_f4a`(VRC6 と一緒)、`nsd_all2_f4a`(全部入り、バンク切り替えあり)。`#Code "nsd_f4a.bin"` で選びます。
- **NSFP の出力**: `nsc -N -FPout.nsfp song.mml` で、NSFP(NSF と PVI を 1 つにしたファイル)を書き出します。`-FP` を付けなければ NSF だけができます。そのときは、同じ名前の PVI を、NSF の隣に置きます。
- **ビルド(Linux)**: `./build_linux.sh nsd_f4a` でドライバ、`make -C src/nsc` で `nsc` を作ります。CI は、Linux 用と Windows 用の両方を作ります。
- **F4A トラックで使えないもの**: サンプルのループ、リリース、LFO、ピッチベンド、ソフトウェアエンベロープ。アセンブラ出力(`-A`)は、F4A に対応していません。
- **ドキュメント**(MML の書き方と動作、チップ仕様、サンプル作成ツール)は、親のリポジトリにあります:
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A)(`doc/F4A_MML_MANUAL.md`、`doc/F4A_CHIP_SPEC.md`、F4A Studio)。
- サンプルの MML は `sample/f4a/f4a_test.mml` にあります。

---

👉 **Full documentation (Japanese):**  
https://shaw02.github.io/nsdlib/

---

## ✨ Features

- NES APU sound driver (2A03)
- Supports **NSF (NES Sound Format)**
- Short MML–style music description optimized for NES
- MML compiler (**nsc.exe**) supporting multiple output formats
- Designed for both **game embedding** and **standalone music**
- Suitable for real hardware and emulators
- Compact and cycle-conscious implementation
- Compatible with **cc65 / ca65** toolchains

---

## 🚀 Quick Start

This README intentionally stays short.

For **setup, build instructions, driver integration, and detailed explanations**,  
please refer to the official manual:

📘 **NSD.Lib Manual**  
https://shaw02.github.io/nsdlib/

Typical workflows:

### 🎮 Game Development

1. Write music using **Short MML**
2. Convert MML to ca65 assembly using `nsc.exe`
3. Assemble and link with your NES game
4. Call the sound driver each frame from the game loop

### 🎵 Chiptune / NSF Music

1. Write music using **MML**
2. Convert MML directly into an **NSF file** using `nsc.exe`
3. Play the NSF on emulators, players, or real hardware

---

## 🎼 MML Compiler (nsc.exe)

The MML compiler supports the following conversions:

- **MML → ca65 assembly source**  
  For embedding music into NES game programs

- **MML → NSF (NES Sound Format)**  
  For standalone music and chiptune distribution

➡️ **Short MML format and compiler reference:**  
https://shaw02.github.io/nsdlib/nsc_asm.html

---

## 📁 Repository Structure

    nsdlib/
    ├── bin/        ; binary for NSF (NES Sound Format)
    ├── lib/        ; library for cc65 & ca65
    ├── include/    ; include files for cc65 & ca65
    ├── src/        ; sound driver & MML compiler source
    ├── sample/     ; sample NES programs and music data
    ├── docs/       ; documents

Each directory is explained in detail in the manual.

---

## 🧰 Requirements

- NES toolchain (**cc65 / ca65**)
- NES emulator, NSF player, or real hardware
- Basic knowledge of NES programming or chiptune composition

---

## 📚 Documentation

- 📘 **Main Manual**  
  https://shaw02.github.io/nsdlib/

- 🎼 **MML Compiler (nsc.exe) Usage**  
  https://shaw02.github.io/nsdlib/usage_nsc.html  
  *Command-line usage and conversion options*

- 🎮 **Sound Driver / Library Usage & API Reference**  
  https://shaw02.github.io/nsdlib/usage_nsd.html  
  *Driver initialization, per-frame calls, and function reference*

- 🧠 **GitHub Wiki (Notes & Design)**  
  https://github.com/Shaw02/nsdlib/wiki

---

## ❤️ Contributing

Issues and pull requests are welcome.

When reporting bugs, please include:
- Emulator, NSF player, or hardware used
- Minimal reproduction steps
- MML or source code, if applicable

---

## 📄 License

This project is released under the **BSD 2-Clause License** (the license and copyright follow the original repository).  
このプロジェクトは **BSD 2-Clause License** です(ライセンスと著作権は、元のリポジトリに従います)。  
See [LICENSE.md](LICENSE.md) for details.

---

## ✍ Author

S.W.  
NES sound driver & MML compiler / homebrew & chiptune development
