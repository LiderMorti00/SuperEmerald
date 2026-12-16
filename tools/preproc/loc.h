// Build-time text localization for preproc (Super Emerald).
//
// -t DIR   translation tables: DIR/<source file>.tbl, one line per string:
//          <16 hex digit FNV-1a hash of the English source text>\t<translated text>
//          The text uses the same syntax as the source (\n, {PLAYER}, $ ...).
// -x FILE  append every translatable string seen to FILE (used by 'make loc-dump').
//
// Strings are identified by the file they are written in plus a hash of their
// English source text, exactly as it appears between the quotes (pieces of a
// multi-line string are concatenated). Without -t and -x preproc output is
// unchanged.

#ifndef LOC_H
#define LOC_H

#include <string>
#include <vector>
#include <cstdint>

void LocInit(const char *tableDir, const char *dumpPath, const char *translationUnit);
bool LocActive();
std::uint64_t LocHash(const std::string &raw);

// Records the string (if dumping) and returns true with the converted
// translation in 'out' if the table for 'file' has one.
bool LocTranslate(const char *kind, const std::string &file, long line, const std::string &context,
                  const std::string &raw, std::vector<unsigned char> &out);

#endif // LOC_H
