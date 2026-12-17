// Per-language asset overrides, shared by preproc and scaninc.
//
// When LOC_OVERRIDE_DIR is set (the Spanish build sets it to
// localization/graphics/es), an INCBIN/INCGFX path whose source file also
// exists under that directory is redirected there. Generated suffixes
// (.smolTM, .4bpp, ...) are stripped to find the source, so a translated
// "graphics/x.bin" also replaces "graphics/x.bin.smolTM" and "graphics/x.png"
// replaces "graphics/x.4bpp". Both tools must
// resolve paths the same way so the dependency rules match what is read.
#ifndef LOC_OVERRIDE_H
#define LOC_OVERRIDE_H

#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <sys/stat.h>

// Override files that could replace a path (generated files excluded). scaninc
// records them so the build notices when a translated file is added or removed.
inline std::set<std::string> &LocProbeSet()
{
    static std::set<std::string> probes;
    return probes;
}

static inline bool LocIsGenerated(const std::string &p)
{
    static const char *const generated[] = {
        ".smolTM", ".smol", ".fastSmol", ".rlfast", ".lz", ".rl",
        ".1bpp", ".4bpp", ".8bpp", ".gbapal",
    };
    for (const char *ext : generated)
    {
        size_t n = std::strlen(ext);
        if (p.size() > n && p.compare(p.size() - n, n, ext) == 0)
            return true;
    }
    return false;
}

static inline std::string LocOverridePath(const std::string &path)
{
    const char *dir = std::getenv("LOC_OVERRIDE_DIR");
    if (dir == nullptr || *dir == '\0' || path.empty())
        return path;
    static const char *const generated[] = {
        ".smolTM", ".smol", ".fastSmol", ".rlfast", ".lz", ".rl",
        ".1bpp", ".4bpp", ".8bpp", ".gbapal",
    };
    // Palettes: a translated .png only replaces pixels. A palette is
    // overridden only by a translated "x.pal" for "x.gbapal", so translated
    // images always keep the original colours.
    if (path.find(".gbapal") != std::string::npos)
    {
        std::string stem = path.substr(0, path.find(".gbapal"));
        if (stem.size() > 4 && stem.compare(stem.size() - 4, 4, ".png") == 0)
            return path;
        LocProbeSet().insert(stem + ".pal");
        struct stat st;
        if (stat((std::string(dir) + "/" + stem + ".pal").c_str(), &st) == 0)
            return std::string(dir) + "/" + path;
        return path;
    }
    std::string base = path;
    for (;;)
    {
        struct stat st;
        std::string cand = std::string(dir) + "/" + base;
        if (!LocIsGenerated(base))
            LocProbeSet().insert(base);
        if (base != path)
        {
            LocProbeSet().insert(base + ".png");
            LocProbeSet().insert(base + ".pal");
        }
        // "x.4bpp" is made from "x.png" and "x.gbapal" from "x.pal" or "x.png".
        // A generated file left in the override directory is not a source:
        // only the .png/.pal it was made from decides whether to override.
        if ((!LocIsGenerated(base) && stat(cand.c_str(), &st) == 0)
         || (base != path && stat((cand + ".png").c_str(), &st) == 0)
         || (base != path && stat((cand + ".pal").c_str(), &st) == 0))
            return std::string(dir) + "/" + path;
        bool stripped = false;
        for (const char *ext : generated)
        {
            size_t n = std::strlen(ext);
            if (base.size() > n && base.compare(base.size() - n, n, ext) == 0)
            {
                base.resize(base.size() - n);
                stripped = true;
                break;
            }
        }
        if (!stripped)
            return path;
    }
}

// INCGFX("x.png", ".gbapal") makes a palette from an image: a translated
// image never changes the colours, so palettes keep the original source.
static inline std::string LocOverrideGfxSource(const std::string &source, const std::string &extensions)
{
    if (extensions.find(".gbapal") != std::string::npos)
        return LocOverridePath(source + extensions) == source + extensions
             ? source
             : LocOverridePath(source);
    return LocOverridePath(source);
}

#endif // LOC_OVERRIDE_H
