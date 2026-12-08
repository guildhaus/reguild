"""sdk_libs: fetch the original's SDK import libraries from Microsoft's own distributions, check and install them.

    python tools/toolchain/sdk_libs.py --7z C:/Tools/7za/x64/7za.exe [--dl C:/Tools/_dl] [--psdk C:/Tools/PSDK3672]
                                       [--dxsdk81 C:/Tools/DXSDK81] [--dx7 C:/Tools/DXSDK7A]
                                       [--vc6sp5crt C:/Tools/VC6SP5CRT]

What it installs (decompanion.toml [paths] psdk / dxsdk81; see README.md beside this script and notes/vc6-data.md,
"Whole-exe: s27"):

* {psdk}/Lib: Kernel32 User32 Gdi32 AdvAPI32 Ole32 WinMM WS2_32 .Lib of the Platform SDK 5.2.3672.1 (August 2002),
  from download.microsoft.com's PSDK-FULL cab chain (parts 1..6 hold setup/CoreSDK-common.2.0.cab, the x86 libs);
* {dxsdk81}/lib: ddraw.lib, dxguid.lib, strmiids.lib of the DirectX 8.1 SDK (dx81sdk_full.exe, archive.org item
  dx81sdk_full, Authenticode-signed by Microsoft);
* with --dx7 only: {dx7}/lib/dinput.lib of the DirectX 7.0a SDK (dx7adxf.exe, archive.org item dx7adxf, signed by
  Microsoft). The original was linked with it, but the project does not use it (its long-format DirectInputCreateA
  thunk changes the /OPT:ICF survivors).
* with --vc6sp5crt only: {vc6sp5crt}/LIBCMT.LIB of Visual C++ 6.0 SP5 (vs6sp5.exe, archive.org item vs6sp5, signed by
  Microsoft; vc98/lib/libcmt.lib in the VS6sp51..10.cab chain): the server's CRT, Utc12_C 8047 as the server.dll's Rich
  header (the toolchain's own LIBCMT.LIB is SP6's 9782 rebuild).

Every download and every installed library is checked against the sha256 below; on Windows the Authenticode
signature of each download is checked too (PowerShell Get-AuthenticodeSignature: Valid, signer Microsoft). No
downloaded program is run: 7-Zip (--7z, the official 7za console build from www.7-zip.org) extracts the files.
Downloads go to --dl/<name>/, extraction to a fresh temporary folder; only the listed libraries are copied out.
Python's standard library only; a generic User-Agent.
"""
import argparse, hashlib, os, shutil, subprocess, sys, tempfile, urllib.request

UA = "Mozilla/5.0"
PSDK_URL = "https://download.microsoft.com/download/platformsdk/sdk/update/win98mexp/en-us/3672.1/FULL/PSDK-FULL.{}.cab"
PSDK_PARTS = {  # part: (size, sha256); 20 parts in all, the first 6 hold CoreSDK-common.2.0.cab
    1: (26221140, "e32654e5b3d217df897a23d631cb6917356575e212139f296b3e6fa77d13d46e"),
    2: (26221140, "c17bddff306c61a654d0d5db7d25d129f382fbb7497af6e3ac475ab29fcfc67d"),
    3: (26221140, "60d4a5bf45e5d8d7fc92f77fe322906cb6221324bd0bcaa64cf8b3690a95bc58"),
    4: (26221140, "c7b89559e40f0ad6287a380acd2b7474230ba24965cf2a4bba32b7cc67dfbb57"),
    5: (26221140, "088289bad48d39472d0017e19647c123c1821ee128e978fec2aa7596c1950e34"),
    6: (26221140, "b8ba1e9f89a5e6fb3e1f9e38d62fd0105871f3a47f13c64d89372fe7d5bab7c9"),
}
PSDK_INNER = ("setup\\CoreSDK-common.2.0.cab", "8c679d8953ac2633e42b2a8f021709b8d02620078d0511b2437587ddd3ac0761")
PSDK_LIBS = {  # installed name: (member of the inner cab, sha256)
    "Kernel32.Lib": ("Kernel32_Lib.1D186BB7_0E01_4EF7_A17F_6F37CEEEE822", "4c6f8667c02e990c496b1054429e01f3d7d1160323ac46b7771013ceaa4cb389"),
    "User32.Lib": ("User32_Lib.95CE7DF8_A68D_11D2_A852_00C04FC2A854", "8096fb794ee3a86d690f400d9ac7a043a3a047421e46b45bc069efc325473593"),
    "Gdi32.Lib": ("Gdi32_Lib.EE6D822F_F27C_44A2_8A2F_707E2C2210B7", "52afc34ebfb1ee7b699cf3f36da11b963db1a754a725437c48c4c1f082b5041b"),
    "AdvAPI32.Lib": ("AdvAPI32_Lib.5671A8BE_0CD8_42AB_9777_E3AEA0E078CD", "faf95352b1d6070d22334384f7b3be9c5499d8095e00fa9dd9c956f6e019ae6d"),
    "Ole32.Lib": ("Ole32_Lib.E720EA89_D136_4D53_90D8_CBD30115B841", "83795e2baf174b00420286efeed81cc775f0305dabbf51f591c43ebcdd420301"),
    "WinMM.Lib": ("WinMM_Lib.95CE7E01_A68D_11D2_A852_00C04FC2A854", "fcee69d2bdcb20e77a88ad30fb73eeda4c08982ca8b3ba857313ec77a1000044"),
    "WS2_32.Lib": ("WS2_32_Lib.95CE7E07_A68D_11D2_A852_00C04FC2A854", "cc8b3c9a60650011c037a38fdafed1d42e52d87e6bf7b53e7ffb78ac6bb77650"),
}
DX81 = ("https://archive.org/download/dx81sdk_full/dx81sdk_full.exe", "dx81sdk_full.exe", 173778784,
        "73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02")
DX81_LIBS = {
    "ddraw.lib": ("DXF\\DXSDK\\lib\\ddraw.lib", "6e9e94271645a16f5dee111cf380eaea1dd03bafcfab676d4198cfd7900de036"),
    "dxguid.lib": ("DXF\\DXSDK\\lib\\dxguid.lib", "73a147b9ff6e4527e543e9a436cb244adcdae4ad89b89df51a0634f9a8c13682"),
    "strmiids.lib": ("DXF\\DXSDK\\lib\\strmiids.lib", "7026a267078cf2a4b98f6b0abaff33cb9a0f2a65a65f98dcbc829dcd2dc74e55"),
}
DX7A = ("https://archive.org/download/dx7adxf/dx7adxf.exe", "dx7adxf.exe", 128089312,
        "c0b2bb400322a12e66d0c724825be7146583315fc08e54f3a287cfb30c363540")
DX7A_LIBS = {"dinput.lib": ("DXF\\lib\\dinput.lib", "ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332")}
VS6SP5 = ("https://archive.org/download/vs6sp5/vs6sp5.exe", "vs6sp5.exe", 136410832,
          "10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604")
VS6SP5_CABS = ["VS6sp5{}.cab".format(k) for k in range(1, 11)]  # one multi-volume chain; LIBCMT.LIB spans volumes
VS6SP5_LIBS = {"LIBCMT.LIB": ("vc98\\lib\\libcmt.lib", "28b9f04962378ec4668072f37d7fd2835cd6cacc17b40cf22002c57bd8e76714")}


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def fetch(url, path, size, digest):
    """Download url to path unless a file with the right hash is there; check size and sha256."""
    if os.path.exists(path) and os.path.getsize(path) == size and sha256(path) == digest:
        print("  have  ", path)
        return
    os.makedirs(os.path.dirname(path), exist_ok=True)
    print("  fetch ", url)
    req = urllib.request.Request(url, headers={"User-Agent": UA})
    with urllib.request.urlopen(req, timeout=120) as r, open(path + ".part", "wb") as f:
        shutil.copyfileobj(r, f, 1 << 20)
    os.replace(path + ".part", path)
    got = (os.path.getsize(path), sha256(path))
    if got != (size, digest):
        sys.exit(f"{path}: size/sha256 {got} != {(size, digest)}")


def check_signature(path):
    """Authenticode: Valid and signed by Microsoft (Windows only; skipped elsewhere)."""
    if os.name != "nt":
        return
    ps = ("$s = Get-AuthenticodeSignature -LiteralPath $env:SDKLIBS_FILE; "
          "'{0}|{1}' -f $s.Status, $s.SignerCertificate.Subject")
    shell = shutil.which("pwsh") or "powershell"  # PowerShell 7 first: under it, Windows PowerShell may fail to load
    r = subprocess.run([shell, "-NoProfile", "-Command", ps], capture_output=True, text=True,  # the Security module
                       encoding="utf-8", errors="replace", env=dict(os.environ, SDKLIBS_FILE=path))
    out = r.stdout.strip()
    status, _, subject = out.splitlines()[-1].partition("|") if out else ("", "", "")
    if status != "Valid" or "CN=Microsoft Corporation" not in subject:
        sys.exit(f"{path}: Authenticode {out!r} {r.stderr.strip()[:300]}")
    print("  signed", os.path.basename(path), "->", status)


def extract(sevenzip, archive, members, out_dir):
    """7-Zip: the named members of archive (a multi-volume cab chain: its first part) into out_dir, flat."""
    r = subprocess.run([sevenzip, "e", "-y", "-o" + out_dir, archive] + list(members), capture_output=True, text=True,
                       encoding="utf-8", errors="replace", cwd=os.path.dirname(archive))
    for m in members:
        if not os.path.exists(os.path.join(out_dir, m.split("\\")[-1])):
            sys.exit(f"{archive}: {m} not extracted\n{r.stdout}{r.stderr}")


def install(src_dir, table, dest):
    os.makedirs(dest, exist_ok=True)
    for name, (member, digest) in table.items():
        src = os.path.join(src_dir, member.split("\\")[-1])
        if sha256(src) != digest:
            sys.exit(f"{src}: sha256 {sha256(src)} != {digest}")
        shutil.copyfile(src, os.path.join(dest, name))
        print("  lib   ", os.path.join(dest, name), digest)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--7z", dest="sevenzip", required=True, help="7za.exe (www.7-zip.org, 7-Zip Extra)")
    ap.add_argument("--dl", default="C:/Tools/_dl", help="download folder (one subfolder per download)")
    ap.add_argument("--psdk", default="C:/Tools/PSDK3672")
    ap.add_argument("--dxsdk81", default="C:/Tools/DXSDK81")
    ap.add_argument("--dx7", default=None, help="also install the DirectX 7.0a dinput.lib here (not used by the build)")
    ap.add_argument("--vc6sp5crt", default=None, help="also install VC6 SP5's LIBCMT.LIB here (the server's CRT)")
    a = ap.parse_args()

    print("Platform SDK 5.2.3672.1")
    d = os.path.join(a.dl, "psdk3672")
    for k, (size, digest) in PSDK_PARTS.items():
        p = os.path.join(d, f"PSDK-FULL.{k}.cab")
        fetch(PSDK_URL.format(k), p, size, digest)
        check_signature(p)
    with tempfile.TemporaryDirectory(prefix="psdk3672-") as t:
        extract(a.sevenzip, os.path.join(d, "PSDK-FULL.1.cab"), [PSDK_INNER[0]], t)
        inner = os.path.join(t, PSDK_INNER[0].split("\\")[-1])
        if sha256(inner) != PSDK_INNER[1]:
            sys.exit(f"{inner}: sha256 mismatch")
        check_signature(inner)
        libs = os.path.join(t, "libs")
        extract(a.sevenzip, inner, [m for m, _ in PSDK_LIBS.values()], libs)
        install(libs, PSDK_LIBS, os.path.join(a.psdk, "Lib"))

    for title, (url, name, size, digest), table, dest in (
            ("DirectX 8.1 SDK", DX81, DX81_LIBS, a.dxsdk81),
            ("DirectX 7.0a SDK", DX7A, DX7A_LIBS, a.dx7)):
        if dest is None:
            continue
        print(title)
        p = os.path.join(a.dl, os.path.splitext(name)[0], name)
        fetch(url, p, size, digest)
        check_signature(p)
        with tempfile.TemporaryDirectory(prefix="dxsdk-") as t:
            extract(a.sevenzip, p, [m for m, _ in table.values()], t)
            install(t, table, os.path.join(dest, "lib"))

    if a.vc6sp5crt is not None:
        print("Visual C++ 6.0 SP5 LIBCMT.LIB")
        url, name, size, digest = VS6SP5
        p = os.path.join(a.dl, os.path.splitext(name)[0], name)
        fetch(url, p, size, digest)
        check_signature(p)  # the cabs inside are not signed themselves; the signed package covers them
        with tempfile.TemporaryDirectory(prefix="vs6sp5-") as t:
            extract(a.sevenzip, p, VS6SP5_CABS, t)
            libs = os.path.join(t, "libs")
            extract(a.sevenzip, os.path.join(t, VS6SP5_CABS[0]), [m for m, _ in VS6SP5_LIBS.values()], libs)
            install(libs, VS6SP5_LIBS, a.vc6sp5crt)


if __name__ == "__main__":
    main()
