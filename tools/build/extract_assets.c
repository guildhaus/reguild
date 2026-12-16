/* extract_assets: write the opaque resource assets of the user's own copy of the original image into the build dir.

       extract_assets --image <original.exe> --sha256 <hex> --out <dir> FILE...

   CMakeLists.txt compiles it with the toolchain's own CL when it configures (no other compiler is needed).

   It does what `dcp resources extract` did for the CMake build. First it checks the image's sha256 against the
   declared one. Nothing is written when the hashes differ. Then it writes each FILE that the resource script names
   into <dir>, and rewrites a file only when its content changes, so Ninja's timestamps stay quiet. No byte of an
   asset is committed. The resource script (res/<target>.rc) is source and names the files.

   Supported names (dcp's draft names them this way): icon_<id>.ico, an RT_GROUP_ICON with its RT_ICON images as an
   .ico file. dcp builds .ico files the same way (resources.rs icon_file). It uses the group's language when there is
   one, else the first. Other asset kinds (cursors, bitmaps, raw data) are not needed by gildegold and are refused. */
#define _WIN32_WINNT 0x0400  /* VC6's wincrypt.h declares CryptoAPI only from NT 4 on */
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PROV_RSA_AES
#define PROV_RSA_AES 24
#endif
#ifndef CALG_SHA_256
#define CALG_SHA_256 0x0000800c
#endif

#define RT_ICON_ID 3
#define RT_GROUP_ICON_ID 14

static unsigned char *img;
static size_t img_size;
static unsigned long rsrc_base;  /* file offset of the resource directory */

static void die(const char *fmt, const char *arg)
{
    fprintf(stderr, "extract_assets: ");
    fprintf(stderr, fmt, arg);
    fputc('\n', stderr);
    exit(1);
}

static unsigned long u16(unsigned long o)
{
    if (o + 2 > img_size) die("%s: truncated image", "");
    return img[o] | (img[o + 1] << 8);
}

static unsigned long u32(unsigned long o)
{
    if (o + 4 > img_size) die("%s: truncated image", "");
    return img[o] | (img[o + 1] << 8) | ((unsigned long)img[o + 2] << 16) | ((unsigned long)img[o + 3] << 24);
}

static unsigned char *slurp(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    unsigned char *buf;
    long n;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (unsigned char *)malloc(n ? n : 1);
    if (!buf) die("%s", "out of memory");
    *size = fread(buf, 1, n, f);
    fclose(f);
    return buf;
}

static void sha256_hex(const unsigned char *data, size_t size, char *hex)
{
    HCRYPTPROV prov;
    HCRYPTHASH hash;
    BYTE digest[32];
    DWORD n = sizeof digest;
    int i;
    if (!CryptAcquireContextA(&prov, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) ||
        !CryptCreateHash(prov, CALG_SHA_256, 0, 0, &hash) || !CryptHashData(hash, data, (DWORD)size, 0) ||
        !CryptGetHashParam(hash, HP_HASHVAL, digest, &n, 0))
        die("%s", "SHA-256 is not available (CryptoAPI)");
    CryptDestroyHash(hash);
    CryptReleaseContext(prov, 0);
    for (i = 0; i < 32; i++) sprintf(hex + 2 * i, "%02x", digest[i]);
}

/* the file offset of an RVA */
static unsigned long rva_off(unsigned long rva)
{
    unsigned long pe = u32(0x3c), nsec = u16(pe + 6), sec = pe + 24 + u16(pe + 20), i, vsize, va, rsize, raw, size;
    for (i = 0; i < nsec; i++) {
        vsize = u32(sec + 40 * i + 8);
        va = u32(sec + 40 * i + 12);
        rsize = u32(sec + 40 * i + 16);
        raw = u32(sec + 40 * i + 20);
        size = vsize > rsize ? vsize : rsize;
        if (va <= rva && rva < va + size) return raw + rva - va;
    }
    die("%s: an RVA in no section", "");
    return 0;
}

/* the entry of an id in a resource directory (its target: a subdirectory or a data entry), or 0 */
static unsigned long find(unsigned long dir, unsigned long id, int first)
{
    unsigned long n = u16(dir + 12) + u16(dir + 14), k, name;
    for (k = 0; k < n; k++) {
        name = u32(dir + 16 + 8 * k);
        if (first || (!(name & 0x80000000UL) && name == id)) return u32(dir + 16 + 8 * k + 4);
    }
    return 0;
}

/* the data of type/id: the language `lang` if it is there, else the first; *lang_out gets the one taken */
static unsigned char *resource(unsigned long type, unsigned long id, unsigned long lang, unsigned long *lang_out,
                               unsigned long *size)
{
    unsigned long t, n, e = 0, dir, k, cnt;
    t = find(rsrc_base, type, 0);
    if (!t || !(t & 0x80000000UL)) return NULL;
    n = find(rsrc_base + (t & 0x7fffffffUL), id, 0);
    if (!n || !(n & 0x80000000UL)) return NULL;
    dir = rsrc_base + (n & 0x7fffffffUL);
    cnt = u16(dir + 12) + u16(dir + 14);
    for (k = 0; k < cnt && lang != (unsigned long)-1; k++)
        if (u32(dir + 16 + 8 * k) == lang) e = u32(dir + 16 + 8 * k + 4);
    if (!e) {
        if (!cnt) return NULL;
        lang = u32(dir + 16);
        e = u32(dir + 20);
    }
    if (lang_out) *lang_out = lang;
    *size = u32(rsrc_base + e + 4);
    return img + rva_off(u32(rsrc_base + e));
}

/* an .ico from a group (GRPICONDIR) and its images: ICONDIR, one 16-byte entry per image, the images */
static unsigned char *icon_file(unsigned long id, size_t *size)
{
    unsigned long gsize, lang, n, i, at, isize, iid;
    unsigned char *group = resource(RT_GROUP_ICON_ID, id, (unsigned long)-1, &lang, &gsize), *out, *data;
    char num[16];
    sprintf(num, "%lu", id);
    if (!group) die("the image has no icon group %s", num);
    if (gsize < 6 || group[0] || group[1] || group[2] != 1 || group[3]) die("icon group %s: not an icon group", num);
    n = group[4] | (group[5] << 8);
    if (gsize < 6 + 14 * n) die("icon group %s: truncated", num);
    at = 6 + 16 * n;
    out = (unsigned char *)malloc(at);
    if (!out) die("%s", "out of memory");
    memset(out, 0, 6);
    out[2] = 1;
    out[4] = (unsigned char)n;
    out[5] = (unsigned char)(n >> 8);
    for (i = 0; i < n; i++) {
        unsigned char *e = group + 6 + 14 * i;
        iid = e[12] | (e[13] << 8);
        data = resource(RT_ICON_ID, iid, lang, NULL, &isize);
        if (!data) die("icon group %s: an image is missing", num);
        if ((unsigned long)(e[8] | (e[9] << 8) | ((unsigned long)e[10] << 16) | ((unsigned long)e[11] << 24)) != isize)
            die("icon group %s: the group's size differs from the image's", num);
        memcpy(out + 6 + 16 * i, e, 12);
        out[6 + 16 * i + 12] = (unsigned char)at;
        out[6 + 16 * i + 13] = (unsigned char)(at >> 8);
        out[6 + 16 * i + 14] = (unsigned char)(at >> 16);
        out[6 + 16 * i + 15] = (unsigned char)(at >> 24);
        out = (unsigned char *)realloc(out, at + isize);
        if (!out) die("%s", "out of memory");
        memcpy(out + at, data, isize);
        at += isize;
    }
    *size = at;
    return out;
}

int main(int argc, char **argv)
{
    const char *image = NULL, *want = NULL, *out = NULL;
    char hex[65], path[MAX_PATH * 2];
    int i, first;
    unsigned long pe, opt, id;
    size_t size, old_size;
    unsigned char *data, *old;
    FILE *f;

    for (i = 1; i < argc && strncmp(argv[i], "--", 2) == 0; i++) {
        if (strcmp(argv[i], "--image") == 0 && i + 1 < argc) image = argv[++i];
        else if (strcmp(argv[i], "--sha256") == 0 && i + 1 < argc) want = argv[++i];
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) out = argv[++i];
        else die("unknown option %s", argv[i]);
    }
    first = i;
    if (!image || !want || !out || first >= argc)
        die("%s", "usage: extract_assets --image EXE --sha256 HEX --out DIR FILE...");
    img = slurp(image, &img_size);
    if (!img) die("cannot read %s", image);
    sha256_hex(img, img_size, hex);
    if (_stricmp(hex, want) != 0) {
        fprintf(stderr, "extract_assets: %s has sha256 %s, the declared one is %s: nothing extracted\n", image, hex, want);
        return 1;
    }
    pe = u32(0x3c);
    opt = pe + 24;
    rsrc_base = rva_off(u32(opt + (u16(opt) == 0x10b ? 96 : 112) + 2 * 8));
    CreateDirectoryA(out, NULL);
    for (i = first; i < argc; i++) {
        char tail[8];
        if (sscanf(argv[i], "icon_%lu%7s", &id, tail) != 2 || strcmp(tail, ".ico") != 0)
            die("%s: only icon groups (icon_<id>.ico) are supported", argv[i]);
        data = icon_file(id, &size);
        sprintf(path, "%s\\%s", out, argv[i]);
        old = slurp(path, &old_size);
        if (old && old_size == size && memcmp(old, data, size) == 0) continue;
        f = fopen(path, "wb");
        if (!f || fwrite(data, 1, size, f) != size) die("cannot write %s", path);
        fclose(f);
    }
    return 0;
}
