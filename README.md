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

👉 **Full documentation (Japanese) / 詳しいドキュメント(日本語):**  
https://shaw02.github.io/nsdlib/

---

## ✨ Features / 特長

- NES APU sound driver (2A03) / NES の APU(2A03)用サウンドドライバ
- Supports **NSF (NES Sound Format)** / **NSF(NES Sound Format)** に対応
- Short MML–style music description optimized for NES / NES 向けに最適化した、短い MML 風の曲データの書き方
- MML compiler (**nsc.exe**) supporting multiple output formats / 複数の出力形式に対応した MML コンパイラ(**nsc.exe**)
- Designed for both **game embedding** and **standalone music** / **ゲームへの組み込み**と、**単独の曲**の、どちらにも使える設計
- Suitable for real hardware and emulators / 実機とエミュレータの両方に向く
- Compact and cycle-conscious implementation / 小さく、サイクル数を意識した実装
- Compatible with **cc65 / ca65** toolchains / **cc65 / ca65** のツールチェーンに対応

---

## 🚀 Quick Start / はじめに

This README intentionally stays short.  
この README は、あえて短くしてあります。

For **setup, build instructions, driver integration, and detailed explanations**, please refer to the official manual:  
**セットアップ、ビルド方法、ドライバの組み込み、詳しい説明**は、公式のマニュアルを見てください。

📘 **NSD.Lib Manual / NSD.Lib マニュアル**  
https://shaw02.github.io/nsdlib/

Typical workflows / 代表的な使い方:

### 🎮 Game Development / ゲーム開発

1. Write music using **Short MML** / **Short MML** で曲を書く
2. Convert MML to ca65 assembly using `nsc.exe` / `nsc.exe` で MML を ca65 のアセンブラソースに変換する
3. Assemble and link with your NES game / NES のゲームと一緒にアセンブルして、リンクする
4. Call the sound driver each frame from the game loop / ゲームのループから、毎フレーム、サウンドドライバを呼ぶ

### 🎵 Chiptune / NSF Music / チップチューン・NSF の曲

1. Write music using **MML** / **MML** で曲を書く
2. Convert MML directly into an **NSF file** using `nsc.exe` / `nsc.exe` で MML をそのまま **NSF ファイル**に変換する
3. Play the NSF on emulators, players, or real hardware / エミュレータ、プレーヤー、実機で NSF を再生する

---

## 🎼 MML Compiler (nsc.exe) / MML コンパイラ(nsc.exe)

The MML compiler supports the following conversions / 次の変換に対応しています:

- **MML → ca65 assembly source**  
  For embedding music into NES game programs  
  **MML → ca65 のアセンブラソース**  
  NES のゲームのプログラムに、曲を組み込むためのものです。

- **MML → NSF (NES Sound Format)**  
  For standalone music and chiptune distribution  
  **MML → NSF(NES Sound Format)**  
  単独の曲や、チップチューンの配布のためのものです。

➡️ **Short MML format and compiler reference / Short MML の書式とコンパイラの説明:**  
https://shaw02.github.io/nsdlib/nsc_asm.html

---

## 📁 Repository Structure / リポジトリの構成

    nsdlib/
    ├── bin/        ; binary for NSF (NES Sound Format) / NSF 用のバイナリ
    ├── lib/        ; library for cc65 & ca65 / cc65・ca65 用のライブラリ
    ├── include/    ; include files for cc65 & ca65 / cc65・ca65 用のインクルードファイル
    ├── src/        ; sound driver & MML compiler source / サウンドドライバと MML コンパイラのソース
    ├── sample/     ; sample NES programs and music data / サンプルの NES プログラムと曲データ
    ├── docs/       ; documents / ドキュメント

Each directory is explained in detail in the manual.  
各ディレクトリの説明は、マニュアルに詳しく書いてあります。

---

## 🧰 Requirements / 必要なもの

- NES toolchain (**cc65 / ca65**) / NES 用のツールチェーン(**cc65 / ca65**)
- NES emulator, NSF player, or real hardware / NES のエミュレータ、NSF プレーヤー、または実機
- Basic knowledge of NES programming or chiptune composition / NES のプログラミングか、チップチューンの作曲の、基本的な知識

---

## 📚 Documentation / ドキュメント

- 📘 **Main Manual / メインのマニュアル**  
  https://shaw02.github.io/nsdlib/

- 🎼 **MML Compiler (nsc.exe) Usage / MML コンパイラ(nsc.exe)の使い方**  
  https://shaw02.github.io/nsdlib/usage_nsc.html  
  *Command-line usage and conversion options / コマンドラインの使い方と、変換のオプション*

- 🎮 **Sound Driver / Library Usage & API Reference / サウンドドライバ・ライブラリの使い方と API の説明**  
  https://shaw02.github.io/nsdlib/usage_nsd.html  
  *Driver initialization, per-frame calls, and function reference / ドライバの初期化、毎フレームの呼び出し、関数の説明*

- 🧠 **GitHub Wiki (Notes & Design) / GitHub Wiki(メモと設計)**  
  https://github.com/Shaw02/nsdlib/wiki

---

## ❤️ Contributing / 協力について

Issues and pull requests are welcome.  
Issue と Pull Request を歓迎します。

When reporting bugs, please include / 不具合を報告するときは、次を書いてください:
- Emulator, NSF player, or hardware used / 使ったエミュレータ、NSF プレーヤー、または実機
- Minimal reproduction steps / 再現する最小の手順
- MML or source code, if applicable / 該当するなら、MML かソースコード

---

## 📄 License / ライセンス

This project is released under the **BSD 2-Clause License** (the license and copyright follow the original repository).  
このプロジェクトは **BSD 2-Clause License** です(ライセンスと著作権は、元のリポジトリに従います)。  
See [LICENSE.md](LICENSE.md) for details. / 詳しくは [LICENSE.md](LICENSE.md) を見てください。

---

## ✍ Author / 作者

S.W.  
NES sound driver & MML compiler / homebrew & chiptune development  
NES のサウンドドライバと MML コンパイラ / ホームブリューとチップチューンの開発
