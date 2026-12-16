/* vc6cl: the compiler launcher of the CMake build (CMakeLists.txt, cmake/vc6.cmake). It runs VC6 CL.EXE as dcp did.

       vc6cl --root <source dir> --vc6 <toolchain root> [--sysinclude DIR]... -- <CL.EXE> <args...>

   CMakeLists.txt compiles it with the toolchain's own CL when it configures (no other compiler is needed).

   CMake's Ninja generator passes absolute paths to the sources and include directories. VC6 CL spells __FILE__ the
   way the command line names the file. assert, err_Log(__FILE__, ...) and d3d_Error(__FILE__, ...) put that string
   into .data, and LINK keeps .data even where /OPT:REF drops the code. So the launcher:

     * runs CL in the source dir and rewrites every path under it to the relative Windows spelling: src\net.c,
       /Iinclude. These are the paths dcp used (cwd = project root);
     * sets PATH (VC98\Bin and Common\MSDev98\Bin: CL loads MSPDB60.DLL) and INCLUDE (--sysinclude: the toolchain's
       include dirs, which come after the command line's /I as with dcp). The caller's environment adds nothing: LIB
       and INCLUDE come only from here;
     * takes --vc6-depfile=<path> (CMAKE_DEPFILE_FLAGS_C) off the command line. VC6 has no /showIncludes. A CL /E of
       the same unit runs beside the compile, and its #line files become a Makefile depfile for Ninja (deps = gcc);
     * drops CL's echo of the file name and fails on D4002 (an option CL ignores). dcp did the same.

   /Fo stays as CMake gives it (absolute, under the build dir). CL writes the object path into the object's .debug$S
   (S_OBJNAME). The image does not contain it, because LINK drops .debug$S without /DEBUG. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#endif

#define MAXARGS 512
#define MAXINC 16

static char root[MAX_PATH];       /* the source dir, absolute, without a trailing backslash */
static char build_cwd[MAX_PATH];  /* the build dir (Ninja runs the command there) */

static void die(const char *msg, const char *arg)
{
    fprintf(stderr, "vc6cl: %s%s\n", msg, arg ? arg : "");
    exit(1);
}

static char *dup(const char *s)
{
    char *p = (char *)malloc(strlen(s) + 1);
    if (!p) die("out of memory", NULL);
    strcpy(p, s);
    return p;
}

static char *cat2(const char *a, const char *b)
{
    char *p = (char *)malloc(strlen(a) + strlen(b) + 1);
    if (!p) die("out of memory", NULL);
    strcpy(p, a);
    strcat(p, b);
    return p;
}

/* p made absolute against the current dir (the build dir) and normalized (backslashes, no . or ..) */
static char *full(const char *p)
{
    char buf[MAX_PATH * 2], *part;
    DWORD n = GetFullPathNameA(p, sizeof buf, buf, &part);
    if (n == 0 || n >= sizeof buf) die("bad path: ", p);
    return dup(buf);
}

/* a path under the source dir as dcp spelt it (relative, backslashes); every other path absolute */
static char *rel(const char *p)
{
    char *a = full(p);
    size_t n = strlen(root);
    if (_strnicmp(a, root, n) == 0 && a[n] == '\\') return a + n + 1;
    return a;
}

static int exists(const char *p)
{
    return GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES;
}

static int is_file(const char *p)
{
    DWORD a = GetFileAttributesA(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static int starts_ci(const char *s, const char *prefix)
{
    return _strnicmp(s, prefix, strlen(prefix)) == 0;
}

/* one argument quoted for CreateProcess as the MS C runtime parses it back (subprocess.list2cmdline) */
static void append_arg(char *cmd, size_t cap, const char *a)
{
    size_t len = strlen(cmd);
    int quote = *a == 0 || strpbrk(a, " \t\"") != NULL;
    int bs = 0;
    const char *s;
    if (len + strlen(a) * 2 + 4 >= cap) die("command line too long", NULL);
    if (len) cmd[len++] = ' ';
    if (quote) cmd[len++] = '"';
    for (s = a; *s; s++) {
        if (*s == '\\') {
            bs++;
        } else if (*s == '"') {
            while (bs-- > 0) cmd[len++] = '\\';
            bs = 0;
            cmd[len++] = '\\';
        } else {
            bs = 0;
        }
        cmd[len++] = *s;
    }
    if (quote) {
        while (bs-- > 0) cmd[len++] = '\\';
        cmd[len++] = '"';
    }
    cmd[len] = 0;
}

static char *command_line(char **argv, int argc)
{
    size_t cap = 65536;
    char *cmd = (char *)malloc(cap);
    int i;
    if (!cmd) die("out of memory", NULL);
    cmd[0] = 0;
    for (i = 0; i < argc; i++) append_arg(cmd, cap, argv[i]);
    return cmd;
}

/* the environment of CL: the caller's without PATH, INCLUDE, LIB, CL, _CL_, LNKCRT_TIME, then PATH and INCLUDE */
static char *environment(const char *vc6, char **sysinc, int nsysinc)
{
    static const char *drop[] = { "PATH=", "INCLUDE=", "LIB=", "CL=", "_CL_=", "LNKCRT_TIME=" };
    char *env = GetEnvironmentStringsA(), *s, *out, *o;
    char sysroot[MAX_PATH], path[MAX_PATH * 4], inc[MAX_PATH * MAXINC + 16];
    size_t total = 0;
    int i, skip;
    for (s = env; *s; s += strlen(s) + 1) total += strlen(s) + 1;
    if (!GetEnvironmentVariableA("SystemRoot", sysroot, sizeof sysroot)) strcpy(sysroot, "C:\\Windows");
    sprintf(path, "PATH=%s\\VC98\\Bin;%s\\Common\\MSDev98\\Bin;%s\\System32", vc6, vc6, sysroot);
    strcpy(inc, "INCLUDE=");
    for (i = 0; i < nsysinc; i++) {
        if (i) strcat(inc, ";");
        strcat(inc, sysinc[i]);
    }
    out = o = (char *)malloc(total + strlen(path) + strlen(inc) + 4);
    if (!out) die("out of memory", NULL);
    for (s = env; *s; s += strlen(s) + 1) {
        skip = 0;
        for (i = 0; i < (int)(sizeof drop / sizeof drop[0]); i++)
            if (starts_ci(s, drop[i])) skip = 1;
        if (skip) continue;
        strcpy(o, s);
        o += strlen(s) + 1;
    }
    strcpy(o, path);
    o += strlen(path) + 1;
    strcpy(o, inc);
    o += strlen(inc) + 1;
    *o = 0;
    FreeEnvironmentStringsA(env);
    return out;
}

static HANDLE spawn(char *cmd, char *env, HANDLE out, HANDLE err)
{
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = out;
    si.hStdError = err;
    if (!CreateProcessA(NULL, cmd, NULL, NULL, TRUE, 0, env, root, &si, &pi)) die("cannot run: ", cmd);
    CloseHandle(pi.hThread);
    return pi.hProcess;
}

static DWORD wait_code(HANDLE proc)
{
    DWORD code = 1;
    WaitForSingleObject(proc, INFINITE);
    GetExitCodeProcess(proc, &code);
    CloseHandle(proc);
    return code;
}

/* all of a file (the CL /E output) as a NUL-terminated buffer */
static char *slurp(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    char *buf;
    long n;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (char *)malloc(n + 1);
    if (!buf) die("out of memory", NULL);
    *size = fread(buf, 1, n, f);
    buf[*size] = 0;
    fclose(f);
    return buf;
}

/* "warning D4ddd" or "Command line warning D" (an option CL ignored) */
static int ignored_option(const char *text)
{
    const char *p;
    if (strstr(text, "Command line warning D")) return 1;
    for (p = text; (p = strstr(p, "warning D4")) != NULL; p++)
        if (isdigit((unsigned char)p[10]) && isdigit((unsigned char)p[11]) && isdigit((unsigned char)p[12]) &&
            !isalnum((unsigned char)p[13]) && p[13] != '_')
            return 1;
    return 0;
}

/* a depfile path: forward slashes, spaces escaped */
static void put_dep(FILE *f, const char *p)
{
    for (; *p; p++) {
        if (*p == '\\') fputc('/', f);
        else if (*p == ' ') fputs("\\ ", f);
        else fputc(*p, f);
    }
}

/* the depfile from the #line files of a CL /E output: each file of this build once, in order of appearance */
static void write_depfile(const char *depfile, const char *obj, char *pre)
{
    char **files = NULL;
    int nfiles = 0, cap = 0, i, dupe;
    char *line, *next, *q, *name, *a, *w;
    const char *target;
    size_t n;
    FILE *f;
    for (line = pre; line && *line; line = next) {
        next = strchr(line, '\n');
        if (next) *next++ = 0;
        if (strncmp(line, "#line", 5) != 0 || (line[5] != ' ' && line[5] != '\t')) continue;
        q = line + 5;
        while (*q == ' ' || *q == '\t') q++;
        if (!isdigit((unsigned char)*q)) continue;
        while (isdigit((unsigned char)*q)) q++;
        if (*q != ' ' && *q != '\t') continue;
        while (*q == ' ' || *q == '\t') q++;
        if (*q++ != '"') continue;
        /* the quoted name up to the closing quote; CL writes a backslash as \\ */
        name = w = q;
        while (*q && *q != '"') {
            if (*q == '\\' && q[1]) {
                *w++ = q[1];
                q += 2;
            } else {
                *w++ = *q++;
            }
        }
        if (*q != '"') continue;
        *w = 0;
        if ((isalpha((unsigned char)name[0]) && name[1] == ':') || name[0] == '\\' || name[0] == '/') {
            a = full(name);
        } else {
            char *joined = cat2(root, "\\");
            char *j2 = cat2(joined, name);
            a = full(j2);
            free(joined);
            free(j2);
        }
        /* a #line N "D:\develop\..." of the sources names the original's path: not a file of this build */
        if (!is_file(a)) continue;
        dupe = 0;
        for (i = 0; i < nfiles; i++)
            if (_stricmp(files[i], a) == 0) dupe = 1;
        if (dupe) continue;
        if (nfiles == cap) {
            cap = cap ? cap * 2 : 64;
            files = (char **)realloc(files, cap * sizeof *files);
            if (!files) die("out of memory", NULL);
        }
        files[nfiles++] = a;
    }
    target = "out";
    if (obj) {
        n = strlen(build_cwd);
        target = (_strnicmp(obj, build_cwd, n) == 0 && obj[n] == '\\') ? obj + n + 1 : obj;
    }
    f = fopen(depfile, "wb");
    if (!f) die("cannot write ", depfile);
    put_dep(f, target);
    fputs(": \\\n", f);
    for (i = 0; i < nfiles; i++) {
        fputs("  ", f);
        put_dep(f, files[i]);
        fputs(" \\\n", f);
    }
    fputs("\n", f);
    fclose(f);
}

/* the parent directories of p, made */
static void make_dirs(const char *p)
{
    char buf[MAX_PATH * 2], *s;
    strcpy(buf, p);
    for (s = buf + 3; *s; s++) {
        if (*s == '\\') {
            *s = 0;
            CreateDirectoryA(buf, NULL);
            *s = '\\';
        }
    }
}

int main(int argc, char **argv)
{
    char *vc6 = NULL, *sysinc[MAXINC], *out_args[MAXARGS], *pre_args[MAXARGS];
    char *depfile = NULL, *obj = NULL, *src, *exe, *env, *cmd, *text, *tmp_name = NULL;
    char base[MAX_PATH], *line, *next, *p;
    int nsysinc = 0, nout = 0, npre = 0, i, ignored;
    DWORD code, got;
    HANDLE rd, wr, proc, pre = NULL, tmp;
    SECURITY_ATTRIBUTES sa;
    size_t tlen = 0, tcap = 65536, pre_size;

    GetCurrentDirectoryA(sizeof build_cwd, build_cwd);
    for (i = 1; i < argc && strcmp(argv[i], "--") != 0; i++) {
        if (strcmp(argv[i], "--root") == 0 && i + 1 < argc) {
            strcpy(root, full(argv[++i]));
        } else if (strcmp(argv[i], "--vc6") == 0 && i + 1 < argc) {
            vc6 = full(argv[++i]);
        } else if (strcmp(argv[i], "--sysinclude") == 0 && i + 1 < argc) {
            if (nsysinc == MAXINC) die("too many --sysinclude", NULL);
            sysinc[nsysinc++] = full(argv[++i]);
        } else {
            die("unknown option ", argv[i]);
        }
    }
    i++;
    if (!root[0] || !vc6 || i >= argc) die("usage: vc6cl --root DIR --vc6 DIR [--sysinclude DIR]... -- CL.EXE ARGS...", NULL);
    p = root + strlen(root);
    while (p > root && p[-1] == '\\') *--p = 0;

    exe = argv[i++];
    out_args[nout++] = exe;
    for (; i < argc; i++) {
        char *a = argv[i];
        if (nout >= MAXARGS - 1) die("too many arguments", NULL);
        if (strncmp(a, "--vc6-depfile=", 14) == 0) {
            depfile = full(a + 14);
        } else if ((starts_ci(a, "/I") || starts_ci(a, "-I")) && strlen(a) > 2) {
            out_args[nout++] = cat2("/I", rel(a + 2));
        } else if (starts_ci(a, "/FO") || starts_ci(a, "-FO")) {
            obj = full(a + 3);
            out_args[nout++] = cat2("/Fo", obj);
        } else if ((starts_ci(a, "/D") || starts_ci(a, "-D")) && strlen(a) > 2) {
            out_args[nout++] = cat2("/D", a + 2);
        } else if (*a != '/' && *a != '-' && exists(a)) {
            out_args[nout++] = rel(a);
        } else {
            out_args[nout++] = a;
        }
    }
    if (nout < 2) die("no source file", NULL);
    src = out_args[nout - 1];
    env = environment(vc6, sysinc, nsysinc);
    if (obj) make_dirs(obj);

    sa.nLength = sizeof sa;
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = TRUE;

    if (depfile) {
        /* the include set: CL /E with the same /D /U /I and language options, beside the compile */
        pre_args[npre++] = exe;
        pre_args[npre++] = "/nologo";
        pre_args[npre++] = "/E";
        for (i = 1; i < nout - 1; i++) {
            char *a = out_args[i];
            if (starts_ci(a, "/D") || starts_ci(a, "/U") || starts_ci(a, "/I") || _stricmp(a, "/X") == 0 ||
                _stricmp(a, "/J") == 0 || _stricmp(a, "/ZA") == 0 || _stricmp(a, "/ZE") == 0)
                pre_args[npre++] = a;
        }
        pre_args[npre++] = src;
        tmp_name = cat2(depfile, ".i");
        tmp = CreateFileA(tmp_name, GENERIC_WRITE, 0, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, NULL);
        if (tmp == INVALID_HANDLE_VALUE) die("cannot write ", tmp_name);
        {
            HANDLE nul = CreateFileA("NUL", GENERIC_WRITE, FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);
            pre = spawn(command_line(pre_args, npre), env, tmp, nul);
            CloseHandle(nul);
        }
        CloseHandle(tmp);
    }

    if (!CreatePipe(&rd, &wr, &sa, 0)) die("CreatePipe failed", NULL);
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    cmd = command_line(out_args, nout);
    proc = spawn(cmd, env, wr, wr);
    CloseHandle(wr);
    text = (char *)malloc(tcap);
    if (!text) die("out of memory", NULL);
    for (;;) {
        if (tlen + 4096 >= tcap) {
            tcap *= 2;
            text = (char *)realloc(text, tcap);
            if (!text) die("out of memory", NULL);
        }
        if (!ReadFile(rd, text + tlen, 4096, &got, NULL) || got == 0) break;
        tlen += got;
    }
    text[tlen] = 0;
    CloseHandle(rd);
    code = wait_code(proc);

    /* CL's output without the echo of the file name and without blank lines */
    p = strrchr(src, '\\');
    strcpy(base, p ? p + 1 : src);
    ignored = code == 0 && ignored_option(text);
    for (line = text; line && *line; line = next) {
        char *b, *e;
        next = strchr(line, '\n');
        if (next) *next++ = 0;
        e = line + strlen(line);
        if (e > line && e[-1] == '\r') *--e = 0;
        for (b = line; *b == ' ' || *b == '\t'; b++);
        while (e > b && (e[-1] == ' ' || e[-1] == '\t')) e--;
        if (e == b) continue;
        if ((size_t)(e - b) == strlen(base) && strncmp(b, base, e - b) == 0) continue;
        fputs(line, stdout);
        fputc('\n', stdout);
    }
    if (ignored) {
        fputs("vc6cl: CL ignored an option (D4xxx): the object is not the one the command asks for\n", stdout);
        code = 1;
    }
    fflush(stdout);

    if (pre) {
        wait_code(pre);
        if (code == 0) {
            char *pre_text = slurp(tmp_name, &pre_size);
            write_depfile(depfile, obj, pre_text ? pre_text : (char *)"");
        }
        DeleteFileA(tmp_name);
    }
    if (code != 0 && obj) DeleteFileA(obj);
    return (int)code;
}
