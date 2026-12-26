# Z-AAC

> **Z 系开源项目导航**：本项目属于 Z 系开源生态。项目入口 [zpascal.net/capabilities.html?cat=media](https://zpascal.net/capabilities.html?cat=media) · 能力与下载总览 [zpascal.net](https://zpascal.net/) · 桌面工作台 [Z-Studio](https://zpascal.net/zstudio.html) · 开源主页 [GitHub @PassByYou888](https://github.com/PassByYou888) · 问题反馈 [Issues](https://github.com/PassByYou888/Z-AAC/issues)

> 中文版：[README.md](README.md) | English version: [README_en.md](README_en.md)

> **开发理念：以人类为中心，借助 AI 的力量。** 老张的所有项目都坚持这一原则：离开 AI 之后，人类仍然可以胜任并接手现有的开发。例如，你现在使用一个仓库的代码继续开发，可以完全脱离 AI，依靠源码、文档和常规工程流程独立完成；AI 只是加速开发的力量，不是接手项目的门槛。

**一个独立的纯 Pascal AAC-LC 编解码库，支持 ADTS / M4A / WAV 读写，兼容 FPC 与 Delphi，MIT 许可证。**

---

## 这个仓库有什么用

- **AAC-LC 编码与解码**：纯 Pascal 实现 ISO/IEC 14496-3 AAC-LC（object type 2）编码器与解码器，13 个标准采样率 7350–96000 Hz、单声道/立体声、8–512 kbps；输出 ADTS 或 M4A，解码输出 float32 PCM。
- **容器与 PCM 读写**：ADTS 读写与逐帧探针、M4A（ISO BMFF 纯音频）读写与 ADTS ↔ M4A 互转、WAV 8/16/24/32-bit PCM 与 32-bit float 及 `WAVE_FORMAT_EXTENSIBLE` 读入、16-bit PCM 写出；提供内存缓冲、标准 `TStream`、文件包装三层接口。
- **零外部依赖**：只使用标准 RTL（`System`、`SysUtils`、`Classes`、`Math`），不依赖 Z 框架、不链接 C 库、不携带 DLL；把 `src\` 整个目录复制到项目即可使用，编译器差异集中在 `AAC.Define.inc` 一个文件。
- **双编译器与已实测平台**：同一份源码在 FPC 3.2.2（Windows x64、Debian 13 x64）与 Delphi 13（Win64、Win32、Linux x64）下通过 129 项自测，并与 FFmpeg 3.4.2 完成双向互操作（FFmpeg 输出由本库解码 SNR 135.52 / 135.53 dB，本库输出经 FFmpeg 解码 SNR 63.86 dB）。
- **可修改、可裁剪、可集成**：MIT 许可，纯源码交付；可按需拆出编码器、解码器、M4A 或 ADTS 相关单元，也可直接作为自己实现或调整 AAC 的起点。
- **降低集成成本与 token 开销**：这是一个剥离后的完善组件，接口、验证结论和演示都已就绪；接入新项目或让 AI 继续修改时，不需要重新阅读原有 Z 体系。

### 适用场景

- 需要 AAC-LC 编解码或 ADTS / M4A 读写的桌面工具、服务端批处理、命令行工具。
- 只需要一个小型音频编解码能力、不想引入 Z 框架、FFmpeg 或外部 DLL 的项目。
- 对部署体积、源码可控性和 FPC / Delphi 双编译器兼容性敏感的项目。
- 作为学习 AAC-LC 编解码、ADTS / M4A 容器格式的参考工程。

如果还需要容器封装、播放、采集、推流或完整多格式编解码，本仓库不承担这些职责，应选择更完整的体系，例如 Z-MediaKit（<https://github.com/PassByYou888/Z-MediaKit>）、MiniAudio 的 Pascal 移植（<https://github.com/PassByYou888/MiniAudioPortPascal>）或 FFmpeg（<https://ffmpeg.org/>）。Z-AAC 也可以作为这些体系底层的 AAC-LC 基础组件使用。

---

## 独立组件说明

Z-AAC 原本是 Z 系中深度绑定 `Z.Define.inc`、`Z.Core`、`TCore_Stream` 等基础库的 `Z.AAC.*` 组件；经 Pascal Unit Rewrite 改名并剥离 Z 系依赖后，它成为一个独立小项目，可以直接复制、修改、分发并集成到任意 FPC / Delphi 工程中，不依赖也不再引入 Z 体系的任何单元。

---

## 算法、著作权与专利说明

> 本节不是法律意见。商业使用请结合所在法域咨询专业律师。

- **著作权与许可**：本仓库的源码、静态表、演示与文档由作者独立编写，按根目录 [`LICENSE`](LICENSE) 中的 MIT 许可证发布（Copyright (c) 2026 老张）。MIT 允许使用、复制、修改、合并、发布、分发、再许可和销售，再分发时需保留版权声明与许可声明；不包含 FAAD2、fdk-aac、FFmpeg 等第三方编解码器的源码或二进制。个别注释引用了参考实现的行为（例如 `AAC.Decoder.pas` 中 TNS 反射系数转 LPC 按 FFmpeg `compute_lpc_coefs` 的 `normalize=0` 语义对齐），代码为独立编写。
- **格式与实现**：实现的是 ISO/IEC 14496-3（MPEG-4 Audio）的 AAC-LC 子集，以及 ADTS、M4A（ISO BMFF）和 WAV 读写。ISO/IEC 标准文本本身受著作权保护，本仓库未附带规范文本；源码中的窗函数、Huffman 码本、量化表等为互操作所需的规范定义数值。
- **算法**：AAC-LC 涉及的 MDCT / IMDCT、Huffman 编码、量化、TNS 等均为公开的数学与工程方法。著作权通常保护具体代码表达，不延及抽象算法、数学公式或格式思想；不同法域的具体认定不同，本说明不构成法律保证。
- **专利**：AAC 不是免版税标准。历史上 Fraunhofer IIS、Dolby、Sony、Nokia、Philips、ETRI、AT&T 等持有 AAC 相关专利，许可通常通过专利池管理（如 Via LA 的 AAC 专利池；MPEG LA 与 Via Licensing 于 2023 年合并为 Via LA）。部分早期专利可能已到期，但专利具有地域性和时效性，各国家/地区状态不同，较晚的改进专利或延续案可能仍有效，不能假设全部免费。商业分发 AAC 编码器或解码器（尤其硬件产品或应用商店软件）在部分国家/地区可能需要取得专利许可；作者未做过专利检索或 FTO 分析，也不提供任何专利许可（MIT 仅涉及代码著作权）。大规模商业分发、硬件嵌入或进入专利活跃市场前，请自行检索专利或咨询专业律师；需要完全免版税的替代方案时可考虑 Opus（作者另有纯 Pascal 的 Z-Opus 仓库）。
- **名称与标识**：`Z-AAC`、`AAC`、`AAC-LC`、`ISO/IEC 14496-3` 等名称仅用于说明格式兼容性，不代表 ISO/IEC、MPEG、Fraunhofer、Dolby 或任何专利池的官方认证、赞助或背书。
- **无担保**：本项目按“现状”提供，不提供任何明示或暗示担保，使用风险由使用者自行承担，详见 [`LICENSE`](LICENSE)。

---

## 仓库结构与使用

```text
src/            AAC-LC 编解码库（9 个 .pas + 2 个 .inc）：AAC.pas 门面、AAC.Encoder / AAC.Decoder / AAC.Filterbank / AAC.Huffman / AAC.BitIO / AAC.Tables / AAC.M4A / AAC.Types 与 AAC.Define.inc
demo/           四台 Lazarus 演示工程（_996_AAC_HelloWorld、_997_AAC_Encode、_998_AAC_Decode、_999_AAC_Probe）、pmmake.pms 构建脚本与 screenshots/（4 张 q50 JPG 截图）
README.md       中文说明
README_en.md    英文说明
LICENSE         MIT 许可证
```

最小使用方式：把 `src\` 加入工程的单元搜索路径（Lazarus 的 `OtherUnitFiles` 或 Delphi 全局 Library Path，使用相对路径），然后 `uses AAC.Types, AAC;`，调用文件接口 `AACEncodeWavFile` / `AACDecodeWavFile` / `AACM4AEncodeWavFile` / `AACM4ADecodeWavFile`，或流接口 `AACEncodeWavStream` / `AACDecodeToPcmStream` / `AACM4AEncodeWavStream` / `AACM4ADecodeToPcm`。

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

构建与演示：演示工程文件由 `pmmake`（Pascal Make / Z-PasMake：<https://github.com/PassByYou888/Z-PasMake>）统一生成，所有工程路径均为相对路径。当前仓库只有 4 个 Lazarus `.lpr`，因此 `demo\pmmake.pms` 生成 4 个 `.lpi`，暂无 `.dproj`（脚本 `kinds = both`，以后新增 `.dpr` 会自动生成对应 `.dproj`）。

```bat
pmmake demo\pmmake.pms --build --mode=Release
lazbuild demo\_996_AAC_HelloWorld\_996_AAC_HelloWorld.lpi
demo\Binary\_996_AAC_HelloWorld.exe --selftest
```

四台演示都支持 `--selftest`（无界面自检，结果写入 `<exe>_run.log`）和 `--shot`（自动截图后退出），日志框锚定四边、随窗口缩放伸缩。

---

## 项目状态与边界

- 核心能力：✅ AAC-LC 编码 / 解码、ADTS 读写与探针、M4A 读写与 ADTS ↔ M4A 互转、WAV 读写（8/16/24/32-bit PCM、32-bit float、`WAVE_FORMAT_EXTENSIBLE`）。
- 编译器验证：✅ FPC 3.2.2（Windows x64、Debian 13 x64）与 Delphi 13（Win64、Win32、Linux x64 交叉编译并在 Debian 13 运行）129 / 129 项自测通过；FFmpeg 3.4.2 双向互操作通过。
- 演示工程：✅ 4 台 Lazarus 工程（`.lpi` + `.lpr` + `.lfm` + `.pas`），`pmmake demo\pmmake.pms --build --mode=Release` 构建全部通过，四台 `--selftest` 全部 PASS，重复运行 `pmmake` 幂等。
- 跨平台：⚠️ 已验证小端 CPU（Windows x64 / Win32 / Linux x86_64）；大端目标在 `AAC.Define.inc` 编译期直接 `{$MESSAGE FATAL}`；macOS、移动端等未实测，需自行验证。
- 能力边界：仅支持 AAC-LC，不支持 Main / SSR / LTP / HE-AAC / HE-AAC v2 / xHE-AAC；编码器只使用 ONLY_LONG 窗，不实现 short 窗切换、MS / IS / PNS / TNS / pulse / FIL / gapless；不含播放器、流媒体协议栈或音频设备功能；无 C ABI / FFI 导出层，无预编译二进制。FPC 与 Delphi 的编码输出可能相差几个字节（RTL 三角函数末位舍入差异），不要断言逐字节一致。

---

## 许可证

**MIT** —— 可自由使用、复制、修改、合并、发布、分发、再许可和销售，再分发时保留版权与许可声明即可；不授予任何 AAC 专利许可。详见 [`LICENSE`](LICENSE)。

---

## 相关项目：Z 系音视频技术体系

Z 系音视频技术体系由**音视频应用框架**、**基础视频支持库**和**基础音频支持库**组成。各仓库之间**没有强制代码依赖**，都能单独复制使用；但在技术体系上它们同属一个整体，由上层应用框架把编解码库集结成一套完整的纯 Pascal 媒体栈。

- **音视频应用框架（上层，集结编解码库）**
  - **[Z-MediaKit](https://github.com/PassByYou888/Z-MediaKit)** —— 纯 Pascal 音视频容器、播放与流媒体框架：原生完成 MP4 / MKV / FLAC 的封装与解封装，调度 H.264 / H.265 视频编解码与 MP3 / AAC / FLAC / Opus 音频编解码（在 `dep/` 中以 `Z.*` 原名随库提供），支持 RTSP / RTMP 推流拉流和以音频为主时钟的原生播放器。
  - **[MiniAudioPortPascal](https://github.com/PassByYou888/MiniAudioPortPascal)** —— 应用级 Pascal 音频框架：把 MP3 / AAC / FLAC / Opus 四个基础音频编解码库（以 `MA.MP3.*` / `MA.AAC.*` / `MA.FLAC.*` / `MA.Opus.*` 形态）连同 MiniAudio 引擎、播放与采集、混音和空间音效集结为一套统一的 `MA.*` 音频栈。
- **基础视频支持库（视频编解码，独立仓库）**
  - **[Z-H264](https://github.com/PassByYou888/Z-H264)** —— 纯 Pascal H.264 Baseline 编解码库：Annex-B 裸流读写门面、片级并行多线程编码、多线程解码、Win64 x64 SIMD，GPL-3.0-or-later。
  - **[Z-H265](https://github.com/PassByYou888/Z-H265)** —— 纯 Pascal H.265/HEVC 帧内 IRAP 编解码库：Annex-B 裸流读写门面、16x16 CTB 帧内编码与解码、片级并行多线程和帧级批解码、Win64 x64 SIMD，GPL-3.0-or-later。
  - **[Z-GIF](https://gitee.com/passbyyou888/Z-GIF)** —— 纯 Pascal GIF87a/GIF89a 编解码库：完整 LZW、精确/中位切分 256 色量化、Floyd-Steinberg 抖动、透明、隔行、delta 动画优化、逐帧合成、TMRaster 门面，GPL-3.0-or-later。
- **基础音频支持库（音频编解码，四个库互不依赖）**
  - **[Z-MP3](https://github.com/PassByYou888/Z-MP3)** —— 独立的纯 Pascal MP3 编解码库（MPEG-1 Layer III 编码器 + 解码器，支持 WAV / ID3 / Xing-LAME）。
  - **[Z-AAC](https://github.com/PassByYou888/Z-AAC)** —— 独立的纯 Pascal AAC-LC 编解码库（支持 ADTS / M4A / WAV 读写）。
  - **[Z-Flac](https://github.com/PassByYou888/Z-Flac)** —— 独立的纯 Pascal 原生 FLAC 编解码库。
  - **[Z-Opus](https://github.com/PassByYou888/Z-Opus)** —— 独立的纯 Pascal Opus（CELT-only）与 Ogg Opus 编解码库。
- **构建工具**：**[Z-PasMake / pmmake](https://github.com/PassByYou888/Z-PasMake)** —— 上述仓库的演示工程统一由 pmmake 生成与构建。

**本仓库在体系中的位置**：本仓库（Z-AAC）是**基础音频支持库**，只解决一种音频格式的编解码；四个基础音频库之间互不依赖。把它们集结成应用级音频框架的是 [MiniAudioPortPascal](https://github.com/PassByYou888/MiniAudioPortPascal)；把音频编解码与视频（[Z-H264](https://github.com/PassByYou888/Z-H264)、[Z-H265](https://github.com/PassByYou888/Z-H265)）连同 MP4 / MKV / FLAC 容器封装、播放与 RTSP / RTMP 推拉流连成一体的是 [Z-MediaKit](https://github.com/PassByYou888/Z-MediaKit)（其 `dep/` 中以 `Z.MP3.*` / `Z.AAC.*` / `Z.FLAC.*` / `Z.Opus.*` 形态带入这些音频编解码单元）。

---

## 技术体系构成

按项目源码文件归类：

- 音频编解码与语音体系（S16）

---

## 代码量统计

- 代码行（非空、非注释）：9,308 行
- 物理行：10,526 行
- 代码文件：21 个
- 语言构成：Pascal 9,308 行（100.0%）
- 统计口径：代码行为非空且非注释行，不统计二进制、窗体与工程描述文件。

---

## AI 重生成成本假设估算

> 说明：本仓库代码不一定是全部由 AI 生成，很多可能由人工编写；以下仅为“如果本项目全部代码由 AI 从零重新生成”的假设性估算，不代表实际发生费用。价格按 2026 年 12 月 API 标价（1 美元 ≈ 7.1 元人民币）；假设白天工作（不使用 DeepSeek 夜间空闲折扣），按统计学估算，平均每个项目会失败 3 次以上；这里按 3 次失败保守计算（1 次成功 + 3 次失败重试，共 4 次尝试），每轮尝试按源码 token 的输入 5 倍、输出 2 倍计算，不含缓存与 Batch 折扣。
>
> 所有项目都不是凭空造出来的，而是在反反复复的失败、跌倒与重试中不断尝试做出来的，这也是 AI 智能体开发项目的常态。在智能体与 AI 时代普及之前，作者经常推翻自己的设计与架构；每一次推翻都是一次进步，每一次推翻也都是从头再来。大家可以从 ZServer4D，以及从 ZNet 到 ZNetV2 等项目的演进中看到这种蛛丝马迹。

- 源码规模：约 129,450 tokens（按 3.34 字符/token 抽样换算）
- 假设 token 消耗：输入约 2,589,000 tokens、输出约 1,035,600 tokens
- DeepSeek（deepseek-v4-pro 白天价）：约 ¥51.26（$7.22）
- Claude（Claude Sonnet 5.5/5.6）：约 ¥110（$15.53）
- GPT（GPT-6.2 Sol）：约 ¥110（$15.53）

---

## 全部 Demo 界面截图

以下截图来自仓库自带的 4 台 Lazarus 演示工程，已用 MemoryRaster 光栅库转为质量 50 的 JPG，保存在 `demo\screenshots\`。

**_996_AAC_HelloWorld**：AAC-LC 入门自检台，选择采样率与声道后一键执行编码/解码往返并查看日志。

![](demo/screenshots/_996_AAC_HelloWorld.jpg)

**_997_AAC_Encode**：编码工作台，生成或选择 WAV 输入并编码为 ADTS / M4A，显示进度与输出文件信息。

![](demo/screenshots/_997_AAC_Encode.jpg)

**_998_AAC_Decode**：解码工作台，读取 ADTS / M4A，显示输入探针并把 AAC 解码为 16-bit PCM WAV。

![](demo/screenshots/_998_AAC_Decode.jpg)

**_999_AAC_Probe**：ADTS 逐帧探针，列出帧头、帧长、声道、采样率与总时长，并分析峰值和 RMS。

![](demo/screenshots/_999_AAC_Probe.jpg)

---

## 授权与法律风险自评清单

> 本清单为工程自评，不构成法律意见，也不构成权利无瑕疵担保；使用或分发前请阅读根 `LICENSE`、`THIRD_PARTY_NOTICES.md` 与 `LICENSES/`。

- **根许可**：MIT（见根目录 `LICENSE`）；第三方组件（如有）保留其原许可。
- **源码再分发**：保留根 `LICENSE`、版权声明、源文件头归属与第三方许可提示；修改第三方文件须保留原声明并注明修改。
- **二进制与模型分发**：随包附带本仓库的许可与第三方声明；若 Release 附件包含第三方库/模型，按上游要求附带其许可全文与归属。
- **商业/闭源分发**：可保留版权与许可声明后使用原创部分；如包含 GPL/LGPL/专有第三方文件，须先逐项核对其义务并替换或取得授权。
- **专利与标准**：如涉及编解码、算法、模型或行业标准，仓库许可不授予专利许可，商业分发前自行做 FTO/专利评估。
- **无担保**：软件按“现状”提供，不附带适销性、特定用途适用性或不侵权担保，使用风险自担。
- **结论**：如不能接受上述任一残余风险，请先替换相关组件、取得授权或停止使用/分发。

## 关于作者

**老张（QQ: 600585）**

看不惯小工具为了一个 AAC 编解码就得拖进整套框架，于是把 AAC 从 Z 系里剥离出来，做成一个可以自由 copy、修改、集成的独立组件。

欢迎提 Issue、PR 或直接拿去集成。采用前请务必自行编译并验证你的实际场景。

**2026**，持续维护中。
