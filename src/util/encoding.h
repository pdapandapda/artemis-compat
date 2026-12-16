// encoding.h — CP932 (Shift_JIS) <-> UTF-8 conversion.
//
// Used to match pack entry names: scripts (UTF-8 after charset decoding) ask
// for paths that a Shift_JIS container stores as raw CP932 bytes.
#pragma once
#include <string>

namespace artc {

// Decode CP932 bytes to UTF-8. Returns false on an invalid sequence.
bool ShiftJisToUtf8(const std::string &in, std::string &out);

// Encode a UTF-8 string to CP932. Unmappable code points make it fail.
bool Utf8ToShiftJis(const std::string &in, std::string &out);

// Decode script bytes to UTF-8 per a system.ini CHARSET value. Accepts
// utf-8/utf8 (returned unchanged when already valid) and shift_jis/sjis/
// cp932/ms932; anything else falls back to Shift_JIS (the engine default).
bool DecodeToUtf8(const std::string &bytes, const std::string &charset,
                  std::string &out);

// Project-wide text charset installed at boot (empty = UTF-8/auto).
void SetTextCharset(const std::string &charset);
const std::string &TextCharset();

// Decode one piece of display text to UTF-8. Script sources and runtime
// values may stay CP932 bytes when a title ships Shift_JIS Lua/iet files
// without a system.ini CHARSET (decoding the source itself would corrupt
// CP932 trail bytes such as 0x5C inside Lua string literals). Valid UTF-8
// passes through; otherwise CP932 is decoded; undecodable bytes are kept.
bool DecodeTextToUtf8(const std::string &in, std::string &out);

} // namespace artc
