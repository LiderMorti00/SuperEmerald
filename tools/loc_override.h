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
#include <string>
#include <sys/stat.h>

static inline std::string LocOverridePath(const std::string &path)
{
    const char *dir = std::getenv("LOC_OVERRIDE_DIR");
    if (dir == nullptr || *dir == '\0' || path.empty())
        return path;
    static const char *const generated[] = {
        ".smolTM", ".smol", ".fastSmol", ".rlfast", ".lz", ".rl",
        ".1bpp", ".4bpp", ".8bpp", ".gbapal",
    };
    std::string base = path;
    for (;;)
    {
        struct stat st;
        std::string cand = std::string(dir) + "/" + base;
        // "x.4bpp" is made from "x.png" and "x.gbapal" from "x.pal" or "x.png".
        if (stat(cand.c_str(), &st) == 0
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

#endif // LOC_OVERRIDE_H
