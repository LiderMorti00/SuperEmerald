// Build-time text localization for preproc (Super Emerald). See loc.h.

#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <stdexcept>
#include "preproc.h"
#include "loc.h"
#include "string_parser.h"

static std::string sTableDir;
static std::FILE *sDump = nullptr;
static std::string sUnit;
static std::map<std::string, std::unique_ptr<std::map<std::uint64_t, std::string>>> sTables;

void LocInit(const char *tableDir, const char *dumpPath, const char *translationUnit)
{
    if (tableDir)
        sTableDir = tableDir;
    if (dumpPath)
    {
        sDump = std::fopen(dumpPath, "a");
        if (!sDump)
            FATAL_ERROR("Failed to open \"%s\" for appending.\n", dumpPath);
    }
    sUnit = translationUnit ? translationUnit : "";
}

bool LocActive()
{
    return sDump != nullptr || !sTableDir.empty();
}

std::uint64_t LocHash(const std::string &raw)
{
    std::uint64_t hash = 0xcbf29ce484222325ULL;
    for (unsigned char c : raw)
        hash = (hash ^ c) * 0x00000100000001b3ULL;
    return hash;
}

static std::string Normalize(std::string file)
{
    const std::string stdinPrefix = "<stdin>/";
    if (file.compare(0, stdinPrefix.size(), stdinPrefix) == 0)
        file = file.substr(stdinPrefix.size());
    while (file.compare(0, 2, "./") == 0)
        file = file.substr(2);
    return file;
}

static const std::map<std::uint64_t, std::string> &Table(const std::string &file)
{
    auto it = sTables.find(file);
    if (it != sTables.end())
        return *it->second;
    auto table = std::unique_ptr<std::map<std::uint64_t, std::string>>(new std::map<std::uint64_t, std::string>());
    std::string path = sTableDir + "/" + file + ".tbl";
    std::FILE *fp = std::fopen(path.c_str(), "rb");
    if (fp)
    {
        std::string line;
        int c;
        long lineNum = 0;
        auto addLine = [&]() {
            lineNum++;
            if (line.empty())
                return;
            if (line.size() < 18 || line[16] != '\t')
                FATAL_ERROR("%s:%ld: malformed translation table line\n", path.c_str(), lineNum);
            std::uint64_t hash = std::strtoull(line.substr(0, 16).c_str(), nullptr, 16);
            (*table)[hash] = line.substr(17);
            line.clear();
        };
        while ((c = std::fgetc(fp)) != EOF)
        {
            if (c == '\n')
                addLine();
            else if (c != '\r')
                line.push_back((char)c);
        }
        addLine();
        std::fclose(fp);
    }
    auto &ref = *table;
    sTables[file] = std::move(table);
    return ref;
}

static void DumpField(const std::string &s)
{
    for (unsigned char c : s)
    {
        if (c == '\t')
            std::fputs("\\t", sDump);
        else if (c == '\n')
            std::fputs("\\n", sDump);
        else if (c == '\r')
            continue;
        else
            std::fputc(c, sDump);
    }
}

bool LocTranslate(const char *kind, const std::string &fileIn, long line, const std::string &context,
                  const std::string &raw, std::vector<unsigned char> &out)
{
    std::string file = Normalize(fileIn);
    std::uint64_t hash = LocHash(raw);
    if (sDump)
    {
        std::fprintf(sDump, "%s\t%s\t%ld\t%s\t", kind, file.c_str(), line, sUnit.c_str());
        DumpField(context);
        std::fprintf(sDump, "\t%016llx\t", (unsigned long long)hash);
        DumpField(raw);
        std::fputc('\n', sDump);
    }
    if (sTableDir.empty())
        return false;
    const auto &table = Table(file);
    auto it = table.find(hash);
    if (it == table.end())
        return false;
    // Parse the translation in pieces, split after line commands outside
    // braces, so no single piece exceeds the parser's buffer.
    const std::string &text = it->second;
    std::vector<std::string> pieces;
    std::string piece;
    int depth = 0;
    for (std::size_t i = 0; i < text.size(); i++)
    {
        char c = text[i];
        piece.push_back(c);
        if (c == '{')
            depth++;
        else if (c == '}' && depth > 0)
            depth--;
        else if (c == '\\' && i + 1 < text.size())
        {
            char n = text[++i];
            piece.push_back(n);
            if (depth == 0 && (n == 'n' || n == 'l' || n == 'p'))
            {
                pieces.push_back(piece);
                piece.clear();
            }
        }
    }
    if (!piece.empty())
        pieces.push_back(piece);
    out.clear();
    for (const std::string &p : pieces)
    {
        std::string quoted = "\"" + p + "\"";
        std::vector<char> buffer(quoted.begin(), quoted.end());
        buffer.push_back('\0');
        unsigned char s[kMaxStringLength];
        int length = 0;
        try
        {
            StringParser parser(buffer.data(), (long)quoted.size());
            long consumed = parser.ParseString(0, s, length);
            if (consumed != (long)quoted.size())
                throw std::runtime_error("unescaped '\"'");
        }
        catch (std::runtime_error &e)
        {
            FATAL_ERROR("%s:%ld: bad translation (%s): %s\n", file.c_str(), line, e.what(), text.c_str());
        }
        out.insert(out.end(), s, s + length);
    }
    return true;
}
