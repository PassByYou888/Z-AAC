{ ****************************************************************************** }
{ * AAC.Define.inc                                                           * }
{ * ------------------------------------------------------------------------ * }
{ * Compiler switches shared by every unit of the standalone Z-AAC library.  * }
{ *                                                                          * }
{ * This include replaces the Z.Define.inc the original Z.AAC sources pulled * }
{ * in from the Z framework. It keeps only what an ISO/IEC 14496-3 AAC-LC    * }
{ * codec needs, so the library depends on nothing outside its own src       * }
{ * folder plus the compiler's standard RTL (System, SysUtils, Classes).     * }
{ *                                                                          * }
{ * Both FPC 3.2.2 (Lazarus) and Delphi 10.3+ are configured from this one   * }
{ * file. The units themselves contain no compiler-specific code paths, so   * }
{ * any future switch that differs between the two compilers belongs here,   * }
{ * never inside a unit.                                                     * }
{ ****************************************************************************** }

{$IFDEF FPC}

  { Delphi dialect. The codec relies on Delphi-mode semantics for default
    parameters, inline, and dynamic array conventions. }
  {$MODE DELPHI}

  { Records with methods (TAACBitReader, TAACBitWriter, TAACFilterbank) and
    nested comments are used throughout the codec. }
  {$MODESWITCH AdvancedRecords}
  {$MODESWITCH NestedProcVars}
  {$MODESWITCH NESTEDCOMMENTS}

  {$NOTES OFF}
  {$COPERATORS OFF}
  {$GOTO ON}
  {$INLINE ON}
  {$MACRO ON}

  { The MDCT/IMDCT and filterbank stages can produce denormal or infinite
    intermediates. Delphi propagates those quietly; turn the FPC floating
    point traps off so both compilers produce the same samples. }
  {$IEEEERRORS OFF}

  { Natural record alignment on every target, 32-bit enums, UTF-8 sources. }
  {$PACKRECORDS C}
  {$PACKENUM 4}
  {$CODEPAGE UTF8}

  { Fixed-size integer and single-precision math is intentional. Range and
    overflow checks must stay off so FPC and Delphi take identical numeric
    paths and produce the same bitstream. }
  {$R-}
  {$Q-}

  { No implicit file I/O checks: every I/O failure is converted to an
    English out aError string by the facade. }
  {$I-}
  {$S-}

  {$OPTIMIZATION LEVEL2}
  {$STACKFRAMES OFF}

{$ELSE FPC}

  { Delphi branch. string is UnicodeString here, and the codec never assumes
    otherwise: WAV tags and MP4 fourcc values are read/written byte by byte
    (ReadTag/WriteTag/PutFourCC), so nothing depends on UTF-16 layout. }
  {$H+}
  {$Q-}
  {$R-}
  {$I-}
  {$B-}
  {$J-}
  {$T-}
  {$X+}
  {$MINENUMSIZE 4}
  {$HINTS OFF}
  {$WARNINGS OFF}
  {$WARN WIDECHAR_REDUCED OFF}
  {$WARN SYMBOL_DEPRECATED OFF}

{$ENDIF FPC}

{ The frozen tables in AAC.Tables.inc and the MSB-first bit reader/writer
  assume a little-endian target. Fail at compile time on a big-endian CPU
  instead of silently producing corrupt audio. }
{$IFDEF FPC_BIG_ENDIAN}
  {$MESSAGE FATAL 'Z-AAC requires a little-endian target'}
{$ENDIF FPC_BIG_ENDIAN}
