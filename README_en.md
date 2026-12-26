# Z-AAC

> **Z-series open-source navigation**: this project is part of the Z-series open-source ecosystem. Project entry [zpascal.net/capabilities.html?cat=media](https://zpascal.net/capabilities.html?cat=media) · Capability and download overview [zpascal.net](https://zpascal.net/) · Desktop workbench [Z-Studio](https://zpascal.net/zstudio.html) · GitHub [@PassByYou888](https://github.com/PassByYou888) · Feedback [Issues](https://github.com/PassByYou888/Z-AAC/issues)

> Chinese version: [README.md](README.md) | English version: [README_en.md](README_en.md)

> **Development philosophy: human-centered, AI-assisted.** All of Lao Zhang's projects follow this principle: without AI, people can still competently take over and continue the existing development. For example, you can take a repository's code and carry on development completely independently of AI, relying on the source code, documentation and standard engineering workflows; AI is a force that accelerates development, not a barrier to taking over a project.

**A standalone pure-Pascal AAC-LC codec library with ADTS / M4A / WAV support, compatible with FPC and Delphi, MIT licensed.**

---

## What this repository is for

- **AAC-LC encoding and decoding**: a pure-Pascal ISO/IEC 14496-3 AAC-LC (object type 2) encoder and decoder supporting all 13 standard sample rates (7350–96000 Hz), mono/stereo and 8–512 kbps; output as ADTS or M4A, decoded output as float32 PCM.
- **Container and PCM I/O**: ADTS reading/writing with per-frame probing, M4A (audio-only ISO BMFF) reading/writing and ADTS ↔ M4A conversion, WAV input for 8/16/24/32-bit PCM, 32-bit float and `WAVE_FORMAT_EXTENSIBLE`, 16-bit PCM output; three API layers — memory buffers, standard `TStream`, and file wrappers.
- **Zero external dependencies**: uses only the standard RTL (`System`, `SysUtils`, `Classes`, `Math`); no Z framework, no C library linkage, no DLLs. Copy the whole `src\` folder into a project and go; compiler differences live in the single file `AAC.Define.inc`.
- **Dual compiler and verified targets**: the same source passes 129 self-test checks under FPC 3.2.2 (Windows x64, Debian 13 x64) and Delphi 13 (Win64, Win32, Linux x64), and interoperates bidirectionally with FFmpeg 3.4.2 (FFmpeg output decoded by this library: SNR 135.52 / 135.53 dB; this library's output decoded by FFmpeg: SNR 63.86 dB).
- **Modifiable, trimmable, integrable**: MIT licensed, source-only; split out the encoder, decoder, M4A or ADTS units as needed, or use it as a starting point for your own AAC work.
- **Lower integration cost and token overhead**: this is a complete component after extraction — API, verification results and demos are ready; integrating into a new project or letting AI modify it does not require reading the original Z ecosystem.

### When to use it

- Desktop tools, server-side batch jobs or command-line tools that need AAC-LC encoding/decoding or ADTS / M4A I/O.
- Projects that only need a small audio codec capability and do not want the Z framework, FFmpeg or external DLLs.
- Projects sensitive to deployment size, source control and FPC / Delphi dual-compiler compatibility.
- A reference project for learning AAC-LC coding and the ADTS / M4A container formats.

If you also need container muxing, playback, capture, streaming or full multi-format codec support, this repository does not cover those; choose a fuller stack such as Z-MediaKit (<https://github.com/PassByYou888/Z-MediaKit>), the MiniAudio Pascal port (<https://github.com/PassByYou888/MiniAudioPortPascal>) or FFmpeg (<https://ffmpeg.org/>). Z-AAC can also serve as the AAC-LC building block underneath those stacks.

---

## About this standalone component

Z-AAC was formerly the `Z.AAC.*` component in the Z ecosystem, deeply bound to base libraries such as `Z.Define.inc`, `Z.Core` and `TCore_Stream`. After renaming with Pascal Unit Rewrite and stripping the Z dependencies, it became a small standalone project that can be copied, modified, distributed and integrated into any FPC / Delphi project, with no dependency on or import of any Z unit.

---

## Algorithms, copyright and patents

> This section is not legal advice. For commercial use, consult a qualified lawyer in your jurisdiction.

- **Copyright and licence**: the source code, static tables, demos and documentation in this repository were written independently by the author and are released under the MIT licence in the root [`LICENSE`](LICENSE) (Copyright (c) 2026 Lao Zhang). MIT permits use, copy, modification, merger, publication, distribution, sublicensing and sale, provided the copyright and licence notices are retained in redistributions. No source code or binaries from third-party codecs such as FAAD2, fdk-aac or FFmpeg are included. A few comments cite the behaviour of reference implementations (for example, the TNS reflection-coefficient-to-LPC step in `AAC.Decoder.pas` follows the `normalize=0` semantics of FFmpeg `compute_lpc_coefs`), but the code was written independently.
- **Format and implementation**: implements the AAC-LC subset of ISO/IEC 14496-3 (MPEG-4 Audio) plus ADTS, M4A (ISO BMFF) and WAV I/O. ISO/IEC standard documents are themselves copyrighted; this repository does not include the specification text. The window functions, Huffman codebooks and quantisation tables in the source are normative values needed for interoperability.
- **Algorithms**: MDCT / IMDCT, Huffman coding, quantisation, TNS and the rest of AAC-LC are public mathematical and engineering methods. Copyright generally protects concrete code expression and does not extend to abstract algorithms, mathematical formulas or format ideas; the exact line differs by jurisdiction, and this note is not a legal guarantee.
- **Patents**: AAC is not a royalty-free standard. AAC-related patents have historically been held by Fraunhofer IIS, Dolby, Sony, Nokia, Philips, ETRI, AT&T and others, with licensing usually administered through patent pools (such as Via LA's AAC pool; MPEG LA and Via Licensing merged into Via LA in 2023). Some early patents may have expired, but patents are territorial and time-limited: status differs by country/region, and later improvement patents or continuations may still be in force, so do not assume all AAC patents are free. Commercially distributing an AAC encoder or decoder (especially in hardware products or app-store software) may require a patent licence in some countries. The author has not performed a patent search or FTO analysis and grants no patent licence (MIT covers code copyright only). Before large-scale commercial distribution, hardware embedding or entering patent-active markets, run your own patent search or consult a lawyer; if you need a fully royalty-free alternative, consider Opus (the author also maintains the pure-Pascal Z-Opus repository).
- **Names and marks**: `Z-AAC`, `AAC`, `AAC-LC` and `ISO/IEC 14496-3` are used only to describe format compatibility and do not imply official certification, sponsorship or endorsement by ISO/IEC, MPEG, Fraunhofer, Dolby or any patent pool.
- **No warranty**: this project is provided "as is", without any express or implied warranty; use is at your own risk. See [`LICENSE`](LICENSE).

---

## Repository layout and usage

```text
src/            AAC-LC codec library (9 .pas files + 2 .inc files): facade AAC.pas, AAC.Encoder / AAC.Decoder / AAC.Filterbank / AAC.Huffman / AAC.BitIO / AAC.Tables / AAC.M4A / AAC.Types, and AAC.Define.inc
demo/           Four Lazarus demo projects (_996_AAC_HelloWorld, _997_AAC_Encode, _998_AAC_Decode, _999_AAC_Probe), the pmmake.pms build script, and screenshots/ (4 quality-50 JPG images)
README.md       Chinese documentation
README_en.md    English documentation
LICENSE         MIT licence
```

Minimal usage: add `src\` to your project's unit search path (Lazarus `OtherUnitFiles` or Delphi global Library Path, using relative paths), then `uses AAC.Types, AAC;` and call the file API `AACEncodeWavFile` / `AACDecodeWavFile` / `AACM4AEncodeWavFile` / `AACM4ADecodeWavFile`, or the stream API `AACEncodeWavStream` / `AACDecodeToPcmStream` / `AACM4AEncodeWavStream` / `AACM4ADecodeToPcm`.

```pascal
uses
  AAC.Types, AAC;

var
  ok: Boolean;
  err: string;
  frames: Int64;
begin
  ok := AACEncodeWavFile('input.wav', 'output.aac', 128, err);
  if ok then
    ok := AACDecodeWavFile('output.aac', 'back.wav', frames, err);
  if not ok then
    WriteLn(err);
end.
```

Building and demos: demo project files are generated by `pmmake` (Pascal Make / Z-PasMake: <https://github.com/PassByYou888/Z-PasMake>), and every path in them is relative. The repository currently has only four Lazarus `.lpr` files, so `demo\pmmake.pms` generates four `.lpi` files and there is no `.dproj` yet (the script uses `kinds = both`, so a future `.dpr` will get its `.dproj` automatically).

```bat
pmmake demo\pmmake.pms --build --mode=Release
lazbuild demo\_996_AAC_HelloWorld\_996_AAC_HelloWorld.lpi
demo\Binary\_996_AAC_HelloWorld.exe --selftest
```

All four demos support `--selftest` (headless self-test, result written to `<exe>_run.log`) and `--shot` (automatic screenshot, then exit); the log memo is anchored on all four edges and resizes with the window.

---

## Project status and boundaries

- Core capabilities: ✅ AAC-LC encode / decode, ADTS read/write and probe, M4A read/write and ADTS ↔ M4A conversion, WAV read/write (8/16/24/32-bit PCM, 32-bit float, `WAVE_FORMAT_EXTENSIBLE`).
- Compiler verification: ✅ 129 / 129 self-test checks pass under FPC 3.2.2 (Windows x64, Debian 13 x64) and Delphi 13 (Win64, Win32, Linux x64 cross-compiled and run on Debian 13); bidirectional FFmpeg 3.4.2 interoperability passes.
- Demo projects: ✅ Four Lazarus projects (`.lpi` + `.lpr` + `.lfm` + `.pas`); `pmmake demo\pmmake.pms --build --mode=Release` builds all four, all four `--selftest` runs pass, and repeated `pmmake` runs are idempotent.
- Cross-platform: ⚠️ Verified on little-endian CPUs (Windows x64 / Win32 / Linux x86_64); big-endian targets trigger a compile-time `{$MESSAGE FATAL}` in `AAC.Define.inc`; macOS, mobile and other platforms are untested — verify them yourself.
- Capability boundaries: AAC-LC only — no Main / SSR / LTP / HE-AAC / HE-AAC v2 / xHE-AAC; the encoder uses ONLY_LONG windows and does not implement short-window switching, MS / IS / PNS / TNS / pulse / FIL / gapless; no player, streaming stack or audio device support; no C ABI / FFI export layer and no prebuilt binaries. FPC and Delphi encoder output may differ by a few bytes (RTL trigonometry last-bit rounding); do not assert byte-identical output across compilers.

---

## License

**MIT** — free to use, copy, modify, merge, publish, distribute, sublicense and sell; retain the copyright and licence notices in redistributions. Grants no AAC patent licence. See [`LICENSE`](LICENSE).

---

## Related projects: the Z audio/video technology family

The Z audio/video family consists of **audio/video application frameworks**, **basic video support libraries** and **basic audio support libraries**. The repositories have **no mandatory code dependency** on each other and each can be used standalone, yet they belong to one technical whole: the upper-layer application frameworks gather the codec libraries into a complete pure-Pascal media stack.

- **Audio/video application frameworks (upper layer, gathering the codec libraries)**
  - **[Z-MediaKit](https://github.com/PassByYou888/Z-MediaKit)** — pure-Pascal audio/video container, playback and streaming framework: natively muxes and demuxes MP4 / MKV / FLAC, drives the H.264 / H.265 video codecs and the MP3 / AAC / FLAC / Opus audio codecs (shipped in its `dep/` under their original `Z.*` names), and provides RTSP/RTMP push and pull plus an audio-master A/V-synchronised native player.
  - **[MiniAudioPortPascal](https://github.com/PassByYou888/MiniAudioPortPascal)** — application-level Pascal audio framework: gathers the four basic audio codec libraries (as `MA.MP3.*` / `MA.AAC.*` / `MA.FLAC.*` / `MA.Opus.*`) with the MiniAudio engine, playback/capture, mixing and spatial audio into one unified `MA.*` audio stack.
- **Basic video support libraries (video codecs, standalone repositories)**
  - **[Z-H264](https://github.com/PassByYou888/Z-H264)** — pure-Pascal H.264 Baseline codec library: Annex-B stream Reader/Writer facade, slice-parallel multithreaded encoder, multithreaded decoder, Win64 x64 SIMD, GPL-3.0-or-later.
  - **[Z-H265](https://github.com/PassByYou888/Z-H265)** — pure-Pascal H.265/HEVC intra-IRAP codec library: Annex-B stream Reader/Writer facade, 16x16-CTB intra encoder and decoder, slice-parallel multithreading and frame-batch decoding, Win64 x64 SIMD, GPL-3.0-or-later.
  - **[Z-GIF](https://gitee.com/passbyyou888/Z-GIF)** — pure-Pascal GIF87a/GIF89a codec library: full LZW, exact/median-cut 256-colour quantisation, Floyd-Steinberg dithering, transparency, interlacing, delta-optimised animation, frame compositing, TMRaster facade, GPL-3.0-or-later.
- **Basic audio support libraries (audio codecs, mutually independent)**
  - **[Z-MP3](https://github.com/PassByYou888/Z-MP3)** — standalone pure-Pascal MP3 codec library (MPEG-1 Layer III encoder + decoder with WAV / ID3 / Xing-LAME support).
  - **[Z-AAC](https://github.com/PassByYou888/Z-AAC)** — standalone pure-Pascal AAC-LC codec library (ADTS / M4A / WAV I/O).
  - **[Z-Flac](https://github.com/PassByYou888/Z-Flac)** — standalone pure-Pascal native FLAC codec library.
  - **[Z-Opus](https://github.com/PassByYou888/Z-Opus)** — standalone pure-Pascal Opus (CELT-only) and Ogg Opus codec library.
- **Build tool**: **[Z-PasMake / pmmake](https://github.com/PassByYou888/Z-PasMake)** — generates and builds the demo projects of these repositories.

**Where this repository fits**: this repository (Z-AAC) is a **basic audio support library** covering a single audio format; the four basic audio libraries do not depend on each other. [MiniAudioPortPascal](https://github.com/PassByYou888/MiniAudioPortPascal) is the application-level audio framework that gathers them; [Z-MediaKit](https://github.com/PassByYou888/Z-MediaKit) joins the audio codecs with video ([Z-H264](https://github.com/PassByYou888/Z-H264), [Z-H265](https://github.com/PassByYou888/Z-H265)), MP4 / MKV / FLAC container muxing, playback and RTSP/RTMP streaming (its `dep/` carries these audio codec units under the `Z.MP3.*` / `Z.AAC.*` / `Z.FLAC.*` / `Z.Opus.*` names).

---

## Technology Systems

Classified by source files:

- Audio Codec & Speech (S16)

---

## Code Statistics

- Code lines (non-empty, non-comment): 9,308
- Physical lines: 10,526
- Code files: 21
- Language breakdown: Pascal 9,308 (100.0%)
- Counting rules: code lines are non-empty, non-comment lines; binaries and form/project descriptor files are excluded.

---

## Hypothetical AI Regeneration Cost Estimate

> Note: This repository was not necessarily written entirely by AI; much of the code may be human-written. The figures below are only a hypothetical budget for regenerating the entire codebase with AI from scratch, not actual expenses. Based on December 2026 API list prices (1 USD ≈ 7.1 CNY), assuming daytime work (no DeepSeek off-peak discount) and, based on statistical estimates, an average of 3 or more failed attempts per project; here we conservatively assume 3 failures (1 success + 3 failed retries = 4 attempts in total), with 5x source tokens for input and 2x for output per attempt, excluding caching and Batch discounts.
>
> No project is conjured out of thin air: every project is built through repeated failures, setbacks, and retries, which is the normal way an AI agent develops software. Before agents and the AI era became mainstream, the author also frequently overturned his own designs and architectures; each overturn was a step forward, and each overturn meant starting over from scratch. Traces of this evolution can be seen in projects such as ZServer4D and in the path from ZNet to ZNetV2.

- Source size: about 129,450 tokens (estimated at 3.34 characters/token)
- Estimated token consumption: about 2,589,000 input tokens, about 1,035,600 output tokens
- DeepSeek (deepseek-v4-pro daytime): about ¥51.26 ($7.22)
- Claude (Claude Sonnet 5.5/5.6): about ¥110 ($15.53)
- GPT (GPT-6.2 Sol): about ¥110 ($15.53)

---

## All demo screenshots

These screenshots come from the four bundled Lazarus demo projects. They were converted to quality-50 JPG with the MemoryRaster library and stored under `demo\screenshots\`.

**_996_AAC_HelloWorld**: AAC-LC quick-start self-test; choose sample rate and channels, run a one-click encode/decode round trip and inspect the log.

![](demo/screenshots/_996_AAC_HelloWorld.jpg)

**_997_AAC_Encode**: encode workbench that generates or accepts a WAV input and encodes it to ADTS / M4A with progress and output details.

![](demo/screenshots/_997_AAC_Encode.jpg)

**_998_AAC_Decode**: decode workbench that reads ADTS / M4A, shows input probe information and decodes AAC to 16-bit PCM WAV.

![](demo/screenshots/_998_AAC_Decode.jpg)

**_999_AAC_Probe**: frame-by-frame ADTS probe listing headers, frame lengths, channels, sample rate and duration, plus peak/RMS analysis.

![](demo/screenshots/_999_AAC_Probe.jpg)

---

## About the author

**Lao Zhang (QQ: 600585)**

Tired of dragging a whole framework into a small tool just to get an AAC codec, he pulled AAC out of the Z ecosystem and turned it into a standalone component that can be freely copied, modified and integrated.

Issues, PRs or direct integration are welcome. Before adopting it, build and verify it against your actual scenario.

**2026**, maintained continuously.
