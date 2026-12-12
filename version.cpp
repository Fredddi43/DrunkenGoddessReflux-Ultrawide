#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <atomic>

// ============================================================================
// Lazy forwarding to System32\version.dll (avoids LoadLibrary inside DllMain)
// ============================================================================
static INIT_ONCE g_verInitOnce = INIT_ONCE_STATIC_INIT;
static HMODULE g_realVer = nullptr;

static BOOL CALLBACK InitRealVersion(PINIT_ONCE, PVOID, PVOID*) {
    wchar_t sysDir[MAX_PATH] = {};
    UINT len = GetSystemDirectoryW(sysDir, MAX_PATH);
    if (len > 0 && len < MAX_PATH - 16) {
        wcscat(sysDir, L"\\version.dll");
        g_realVer = LoadLibraryW(sysDir);
    }
    return TRUE;
}

template <typename Fn>
static Fn GetRealProc(const char* name) {
    InitOnceExecuteOnce(&g_verInitOnce, InitRealVersion, nullptr, nullptr);
    return g_realVer ? reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(g_realVer, name))) : nullptr;
}

extern "C" {

BOOL WINAPI Proxy_GetFileVersionInfoA(LPCSTR a, DWORD b, DWORD c, LPVOID d) {
    using Fn = BOOL(WINAPI*)(LPCSTR, DWORD, DWORD, LPVOID);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoA");
    return fn ? fn(a, b, c, d) : FALSE;
}
int WINAPI Proxy_GetFileVersionInfoByHandle(int a, LPCWSTR b, int c, int d) {
    using Fn = int(WINAPI*)(int, LPCWSTR, int, int);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoByHandle");
    return fn ? fn(a, b, c, d) : 0;
}
BOOL WINAPI Proxy_GetFileVersionInfoExA(DWORD a, LPCSTR b, DWORD c, DWORD d, LPVOID e) {
    using Fn = BOOL(WINAPI*)(DWORD, LPCSTR, DWORD, DWORD, LPVOID);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoExA");
    return fn ? fn(a, b, c, d, e) : FALSE;
}
BOOL WINAPI Proxy_GetFileVersionInfoExW(DWORD a, LPCWSTR b, DWORD c, DWORD d, LPVOID e) {
    using Fn = BOOL(WINAPI*)(DWORD, LPCWSTR, DWORD, DWORD, LPVOID);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoExW");
    return fn ? fn(a, b, c, d, e) : FALSE;
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeA(LPCSTR a, LPDWORD b) {
    using Fn = DWORD(WINAPI*)(LPCSTR, LPDWORD);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoSizeA");
    return fn ? fn(a, b) : 0;
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeExA(DWORD a, LPCSTR b, LPDWORD c) {
    using Fn = DWORD(WINAPI*)(DWORD, LPCSTR, LPDWORD);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoSizeExA");
    return fn ? fn(a, b, c) : 0;
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeExW(DWORD a, LPCWSTR b, LPDWORD c) {
    using Fn = DWORD(WINAPI*)(DWORD, LPCWSTR, LPDWORD);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoSizeExW");
    return fn ? fn(a, b, c) : 0;
}
DWORD WINAPI Proxy_GetFileVersionInfoSizeW(LPCWSTR a, LPDWORD b) {
    using Fn = DWORD(WINAPI*)(LPCWSTR, LPDWORD);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoSizeW");
    return fn ? fn(a, b) : 0;
}
BOOL WINAPI Proxy_GetFileVersionInfoW(LPCWSTR a, DWORD b, DWORD c, LPVOID d) {
    using Fn = BOOL(WINAPI*)(LPCWSTR, DWORD, DWORD, LPVOID);
    auto fn = GetRealProc<Fn>("GetFileVersionInfoW");
    return fn ? fn(a, b, c, d) : FALSE;
}
DWORD WINAPI Proxy_VerFindFileA(DWORD a, LPSTR b, LPSTR c, LPSTR d, LPSTR e, PUINT f, LPSTR g, PUINT h) {
    using Fn = DWORD(WINAPI*)(DWORD, LPSTR, LPSTR, LPSTR, LPSTR, PUINT, LPSTR, PUINT);
    auto fn = GetRealProc<Fn>("VerFindFileA");
    return fn ? fn(a, b, c, d, e, f, g, h) : 0;
}
DWORD WINAPI Proxy_VerFindFileW(DWORD a, LPWSTR b, LPWSTR c, LPWSTR d, LPWSTR e, PUINT f, LPWSTR g, PUINT h) {
    using Fn = DWORD(WINAPI*)(DWORD, LPWSTR, LPWSTR, LPWSTR, LPWSTR, PUINT, LPWSTR, PUINT);
    auto fn = GetRealProc<Fn>("VerFindFileW");
    return fn ? fn(a, b, c, d, e, f, g, h) : 0;
}
DWORD WINAPI Proxy_VerInstallFileA(DWORD a, LPSTR b, LPSTR c, LPSTR d, LPSTR e, LPSTR f, LPSTR g, PUINT h) {
    using Fn = DWORD(WINAPI*)(DWORD, LPSTR, LPSTR, LPSTR, LPSTR, LPSTR, LPSTR, PUINT);
    auto fn = GetRealProc<Fn>("VerInstallFileA");
    return fn ? fn(a, b, c, d, e, f, g, h) : 0;
}
DWORD WINAPI Proxy_VerInstallFileW(DWORD a, LPWSTR b, LPWSTR c, LPWSTR d, LPWSTR e, LPWSTR f, LPWSTR g, PUINT h) {
    using Fn = DWORD(WINAPI*)(DWORD, LPWSTR, LPWSTR, LPWSTR, LPWSTR, LPWSTR, LPWSTR, PUINT);
    auto fn = GetRealProc<Fn>("VerInstallFileW");
    return fn ? fn(a, b, c, d, e, f, g, h) : 0;
}
DWORD WINAPI Proxy_VerLanguageNameA(DWORD a, LPSTR b, DWORD c) {
    using Fn = DWORD(WINAPI*)(DWORD, LPSTR, DWORD);
    auto fn = GetRealProc<Fn>("VerLanguageNameA");
    return fn ? fn(a, b, c) : 0;
}
DWORD WINAPI Proxy_VerLanguageNameW(DWORD a, LPWSTR b, DWORD c) {
    using Fn = DWORD(WINAPI*)(DWORD, LPWSTR, DWORD);
    auto fn = GetRealProc<Fn>("VerLanguageNameW");
    return fn ? fn(a, b, c) : 0;
}
BOOL WINAPI Proxy_VerQueryValueA(LPCVOID a, LPCSTR b, LPVOID* c, PUINT d) {
    using Fn = BOOL(WINAPI*)(LPCVOID, LPCSTR, LPVOID*, PUINT);
    auto fn = GetRealProc<Fn>("VerQueryValueA");
    return fn ? fn(a, b, c, d) : FALSE;
}
BOOL WINAPI Proxy_VerQueryValueW(LPCVOID a, LPCWSTR b, LPVOID* c, PUINT d) {
    using Fn = BOOL(WINAPI*)(LPCVOID, LPCWSTR, LPVOID*, PUINT);
    auto fn = GetRealProc<Fn>("VerQueryValueW");
    return fn ? fn(a, b, c, d) : FALSE;
}

} // extern "C"

// ============================================================================
// Logging helper (concise by default; create ultrawide_patch_debug.txt next
// to version.dll to enable full UMG widget tree dumping)
// ============================================================================
static FILE* g_logFile = nullptr;
static bool  g_verboseLog = false;

static void LogOpen(HMODULE selfMod) {
    wchar_t path[MAX_PATH] = {};
    if (GetModuleFileNameW(selfMod, path, MAX_PATH) == 0) return;
    wchar_t* slash = wcsrchr(path, L'\\');
    if (!slash) return;
    wcscpy(slash + 1, L"ultrawide_patch_debug.txt");
    g_verboseLog = (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES);
    wcscpy(slash + 1, L"ultrawide_patch.log");
    g_logFile = _wfopen(path, L"w");
}

static void Log(const char* fmt, ...) {
    if (!g_logFile) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(g_logFile, fmt, ap);
    fprintf(g_logFile, "\n");
    fflush(g_logFile);
    va_end(ap);
}

// ============================================================================
// Memory / AOB scanning & patching helpers
// ============================================================================
static bool GetTextSection(HMODULE mod, uint8_t*& outBase, size_t& outSize, uintptr_t& outImageEnd) {
    auto base = reinterpret_cast<uint8_t*>(mod);
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    outImageEnd = reinterpret_cast<uintptr_t>(base) + nt->OptionalHeader.SizeOfImage;
    auto sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++sec) {
        if (memcmp(sec->Name, ".text", 5) == 0) {
            outBase = base + sec->VirtualAddress;
            outSize = sec->Misc.VirtualSize;
            return true;
        }
    }
    return false;
}

// Pattern uses -1 as wildcard
static uint8_t* FindPattern(uint8_t* base, size_t size, const int16_t* pat, size_t patLen) {
    if (patLen == 0 || size < patLen) return nullptr;
    const size_t limit = size - patLen;
    const int16_t first = pat[0];
    for (size_t i = 0; i <= limit; ++i) {
        if (first != -1 && base[i] != static_cast<uint8_t>(first)) continue;
        bool ok = true;
        for (size_t j = 1; j < patLen; ++j) {
            if (pat[j] != -1 && base[i + j] != static_cast<uint8_t>(pat[j])) {
                ok = false;
                break;
            }
        }
        if (ok) return base + i;
    }
    return nullptr;
}

static bool PatchBytes(void* addr, const uint8_t* bytes, size_t len) {
    DWORD oldProt = 0;
    if (!VirtualProtect(addr, len, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
    memcpy(addr, bytes, len);
    DWORD dummy = 0;
    VirtualProtect(addr, len, oldProt, &dummy);
    FlushInstructionCache(GetCurrentProcess(), addr, len);
    return true;
}

static void* AllocNear(uintptr_t target, size_t size) {
    SYSTEM_INFO si = {};
    GetSystemInfo(&si);
    const uintptr_t gran = si.dwAllocationGranularity ? si.dwAllocationGranularity : 0x10000;
    const uintptr_t maxDist = 0x70000000ULL; // safely inside +/-2GB rel32 range

    // Search upward first, then downward
    for (int dir = 0; dir < 2; ++dir) {
        uintptr_t start = (dir == 0)
            ? ((target + gran) & ~(gran - 1))
            : ((target - gran) & ~(gran - 1));
        for (uintptr_t step = 0; step < maxDist; step += gran) {
            uintptr_t cand = (dir == 0) ? (start + step) : (start > step ? start - step : 0);
            if (cand < 0x10000) break;
            MEMORY_BASIC_INFORMATION mbi = {};
            if (VirtualQuery(reinterpret_cast<void*>(cand), &mbi, sizeof(mbi)) == 0) break;
            if (mbi.State == MEM_FREE && mbi.RegionSize >= size) {
                uintptr_t aligned = (reinterpret_cast<uintptr_t>(mbi.BaseAddress) + gran - 1) & ~(gran - 1);
                if (aligned + size <= reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize) {
                    int64_t diff = static_cast<int64_t>(aligned) - static_cast<int64_t>(target);
                    if (diff > -0x7FFF0000LL && diff < 0x7FFF0000LL) {
                        void* mem = VirtualAlloc(reinterpret_cast<void*>(aligned), size,
                                                 MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
                        if (mem) return mem;
                    }
                }
            }
        }
    }
    return nullptr;
}

// ============================================================================
// Detour for FMinimalViewInfo::CalculateProjectionMatrixGivenView
// Called from ULocalPlayer::GetProjectionData (main game viewport + mouse raycast)
// ============================================================================
using CalcProjFn = void(*)(void* ViewInfo, uint8_t AspectRatioAxisConstraint, void* Viewport, void* ProjectionData);
static CalcProjFn g_origCalcProj = nullptr;
static std::atomic<uint64_t> g_lastLogKey{0};
static std::atomic<int> g_logCount{0};
static std::atomic<int32_t> g_viewportW{0};
static std::atomic<int32_t> g_viewportH{0};

static void Hook_CalculateProjectionMatrixGivenView(
    void* ViewInfo,
    uint8_t AspectRatioAxisConstraint,
    void* Viewport,
    void* ProjectionData)
{
    if (!ViewInfo || !ProjectionData) {
        g_origCalcProj(ViewInfo, AspectRatioAxisConstraint, Viewport, ProjectionData);
        return;
    }

    auto* vi = reinterpret_cast<uint8_t*>(ViewInfo);
    auto* pd = reinterpret_cast<uint8_t*>(ProjectionData);

    // FSceneViewProjectionData::ViewRect (+0x120): int32 Min.X, Min.Y, Max.X, Max.Y
    auto* rect = reinterpret_cast<int32_t*>(pd + 0x120);
    int32_t vw = rect[2] - rect[0];
    int32_t vh = rect[3] - rect[1];
    if (vw > 0 && vh > 0) {
        g_viewportW.store(vw, std::memory_order_relaxed);
        g_viewportH.store(vh, std::memory_order_relaxed);
    }

    // Activate Hor+ unconstrained ultrawide whenever viewport is wider than 16:9
    if (vw > 0 && vh > 0 && static_cast<int64_t>(vw) * 9 > static_cast<int64_t>(vh) * 16) {
        auto* flagsPtr  = reinterpret_cast<uint32_t*>(vi + 0x68);
        auto* arPtr     = reinterpret_cast<float*>(vi + 0x5c);
        auto* optSetPtr = reinterpret_cast<uint8_t*>(vi + 0x64);

        const uint32_t origFlags = *flagsPtr;
        const float    origAR    = *arPtr;
        const uint8_t  origSet   = *optSetPtr;

        // Clear bConstrainAspectRatio (bit 0) -> removes 16:9 black pillarboxes
        *flagsPtr = origFlags & ~1u;
        // Keep 16:9 reference aspect ratio so MaintainYFOV preserves exact 16:9 vertical FOV (Hor+)
        if (origAR <= 0.01f) {
            *arPtr = 16.0f / 9.0f;
        }
        // Clear per-view AspectRatioAxisConstraint override and force AspectRatio_MaintainYFOV (0)
        *optSetPtr = 0;

        g_origCalcProj(ViewInfo, 0 /* AspectRatio_MaintainYFOV */, Viewport, ProjectionData);

        uint32_t arBits = 0;
        memcpy(&arBits, &origAR, sizeof(arBits));
        uint64_t key = (static_cast<uint64_t>(vw) << 48) ^ (static_cast<uint64_t>(vh) << 32) ^
                       (static_cast<uint64_t>(arBits)) ^ (static_cast<uint64_t>(origFlags & 0x7) << 16) ^
                       static_cast<uint64_t>(AspectRatioAxisConstraint);
        if (g_lastLogKey.exchange(key) != key && g_logCount.fetch_add(1) < 16) {
            const float fov = *reinterpret_cast<const float*>(vi + 0x30);
            const auto* crect = reinterpret_cast<const int32_t*>(pd + 0x148);
            const double p00 = *reinterpret_cast<const double*>(pd + 0xa0);
            const double p11 = *reinterpret_cast<const double*>(pd + 0xc8);
            const double outAR = (p00 > 1e-9) ? (p11 / p00) : 0.0;
            Log("Ultrawide projection active: ViewRect=%dx%d Constrained=(%d,%d)-(%d,%d) FOV=%.2f origFlags=0x%x origAR=%.4f outAR=%.4f (p00=%.4f p11=%.4f)",
                vw, vh, crect[0], crect[1], crect[2], crect[3],
                fov, origFlags & 0x7, origAR, outAR, p00, p11);
        }

        // Restore ViewInfo fields cleanly
        *flagsPtr  = origFlags;
        *arPtr     = origAR;
        *optSetPtr = origSet;
        return;
    }

    g_origCalcProj(ViewInfo, AspectRatioAxisConstraint, Viewport, ProjectionData);
}

// ============================================================================
// Detour for UGameViewportSubsystem::AddWidgetInternal
// Keeps ALL widgets at full 21:9 viewport width (NO 16:9 boxing!) and fixes
// broken 1920x1080 UCanvasPanelSlot anchors directly inside each UWidgetTree.
// ============================================================================
#pragma pack(push, 1)
struct FGameViewportWidgetSlot {
    double AnchorsMinX;               // +0x00
    double AnchorsMinY;               // +0x08
    double AnchorsMaxX;               // +0x10
    double AnchorsMaxY;               // +0x18
    float  OffsetLeft;                // +0x20
    float  OffsetTop;                 // +0x24
    float  OffsetRight;               // +0x28
    float  OffsetBottom;              // +0x2c
    double AlignmentX;                // +0x30
    double AlignmentY;                // +0x38
    int32_t ZOrder;                   // +0x40
    uint8_t bAutoRemoveOnWorldRemoved;// +0x44
    uint8_t Pad[3];                   // +0x45..0x47
};
static_assert(sizeof(FGameViewportWidgetSlot) == 0x48, "FGameViewportWidgetSlot size mismatch");

struct FAnchorData {
    float  OffsetLeft;   // +0x00 (UCanvasPanelSlot +0x38)
    float  OffsetTop;    // +0x04
    float  OffsetRight;  // +0x08
    float  OffsetBottom; // +0x0c
    double AnchorsMinX;  // +0x10 (UCanvasPanelSlot +0x48)
    double AnchorsMinY;  // +0x18
    double AnchorsMaxX;  // +0x20
    double AnchorsMaxY;  // +0x28
    double AlignmentX;   // +0x30 (UCanvasPanelSlot +0x68)
    double AlignmentY;   // +0x38
};
static_assert(sizeof(FAnchorData) == 0x40, "FAnchorData size mismatch");
#pragma pack(pop)

struct FStringUE {
    wchar_t* Data;
    int32_t  Num;
    int32_t  Max;
};

using AddWidgetInternalFn   = bool(*)(void* Subsys, void* Widget, void* Player, const FGameViewportWidgetSlot* Slot);
using FNameToStringFn       = FStringUE*(*)(const void* NamePtr, FStringUE* OutStr);
using FMemoryFreeFn         = void(*)(void* Ptr);
using SetLayoutFn           = void(*)(void* CanvasPanelSlot, const FAnchorData* Layout);
using SetU8PropFn           = void(*)(void* Obj, const uint8_t* ValPtr);

static AddWidgetInternalFn g_origAddWidgetInternal = nullptr;
static FNameToStringFn     g_fnameToString         = nullptr;
static FMemoryFreeFn       g_fmemoryFree           = nullptr;
static SetLayoutFn         g_setCanvasLayout       = nullptr;
static SetU8PropFn         g_setOverlayHAlign      = nullptr;
static SetU8PropFn         g_setOverlayVAlign      = nullptr;

static void ReadFName(const void* namePtr, char* outBuf, size_t outSize) {
    outBuf[0] = '\0';
    if (!namePtr || !g_fnameToString || !g_fmemoryFree) return;
    FStringUE str = { nullptr, 0, 0 };
    g_fnameToString(namePtr, &str);
    if (str.Data && str.Num > 0) {
        size_t n = 0;
        for (int32_t i = 0; i < str.Num && str.Data[i] != 0 && n + 1 < outSize; ++i) {
            wchar_t c = str.Data[i];
            outBuf[n++] = (c < 128) ? static_cast<char>(c) : '?';
        }
        outBuf[n] = '\0';
    }
    if (str.Data) {
        g_fmemoryFree(str.Data);
    }
}

static void GetUObjectName(void* obj, char* outBuf, size_t outSize) {
    outBuf[0] = '\0';
    if (!obj) return;
    ReadFName(reinterpret_cast<uint8_t*>(obj) + 0x18, outBuf, outSize);
}

static void GetUObjectClassName(void* obj, char* outBuf, size_t outSize) {
    outBuf[0] = '\0';
    if (!obj) return;
    auto* cls = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    if (!cls) return;
    ReadFName(reinterpret_cast<uint8_t*>(cls) + 0x18, outBuf, outSize);
}

static bool IsObjectA(void* obj, const char* targetClassName) {
    if (!obj || !targetClassName) return false;
    auto* cls = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(obj) + 0x10);
    if (!cls) return false;
    // FStructBaseChain in UStruct: +0x30 = FStructBaseChain** Array, +0x38 = int32 NumMinusOne
    auto** chain = *reinterpret_cast<uint8_t***>(cls + 0x30);
    int32_t maxIdx = *reinterpret_cast<int32_t*>(cls + 0x38);
    if (!chain || maxIdx < 0 || maxIdx > 64) return false;
    char nameBuf[128];
    for (int32_t i = maxIdx; i >= 0; --i) {
        uint8_t* entry = chain[i];
        if (!entry) continue;
        uint8_t* baseStruct = entry - 0x30;
        ReadFName(baseStruct + 0x18, nameBuf, sizeof(nameBuf));
        if (strcmp(nameBuf, targetClassName) == 0) return true;
    }
    return false;
}

static bool Near(double a, double b, double eps = 0.01) {
    double d = a - b;
    return d >= -eps && d <= eps;
}

static void FixWidgetTreeRecursive(void* widget, const char* rootTag, bool inFullWidthCanvas, int depth) {
    if (!widget || depth > 14) return;

    char wName[96], wClass[96];
    GetUObjectName(widget, wName, sizeof(wName));
    GetUObjectClassName(widget, wClass, sizeof(wClass));

    // If this is a UUserWidget, recurse into its WidgetTree->RootWidget
    if (IsObjectA(widget, "UserWidget")) {
        void* tree = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(widget) + 0x2c0);
        if (tree) {
            void* rootW = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tree) + 0x30);
            if (rootW && rootW != widget) {
                FixWidgetTreeRecursive(rootW, rootTag, inFullWidthCanvas, depth + 1);
            }
        }
        return;
    }

    // Verbose diagnostics for containers & images when ultrawide_patch_debug.txt is present
    if (g_verboseLog) {
        if (IsObjectA(widget, "SizeBox")) {
            auto* sb = reinterpret_cast<uint8_t*>(widget);
            float wOv = *reinterpret_cast<float*>(sb + 0x1a0);
            float hOv = *reinterpret_cast<float*>(sb + 0x1a4);
            if (depth <= 5 || inFullWidthCanvas || (wOv >= 1800.0f && wOv <= 2050.0f)) {
                Log("  [%s] d=%d SizeBox %s (%s) WidthOv=%.1f HeightOv=%.1f full=%d",
                    rootTag, depth, wName, wClass, wOv, hOv, inFullWidthCanvas ? 1 : 0);
            }
        } else if (IsObjectA(widget, "ScaleBox")) {
            auto* sc = reinterpret_cast<uint8_t*>(widget);
            uint8_t stretch = *(sc + 0x190);
            uint8_t dir     = *(sc + 0x191);
            float   uScale  = *reinterpret_cast<float*>(sc + 0x194);
            if (inFullWidthCanvas || depth <= 5) {
                Log("  [%s] d=%d ScaleBox %s (%s) stretch=%u dir=%u scale=%.2f full=%d",
                    rootTag, depth, wName, wClass, stretch, dir, uScale, inFullWidthCanvas ? 1 : 0);
            }
        } else if (IsObjectA(widget, "Image") && inFullWidthCanvas) {
            auto* im = reinterpret_cast<uint8_t*>(widget);
            uint8_t drawAs = *(im + 0x19c);
            float imgW = *reinterpret_cast<float*>(im + 0x1a0);
            float imgH = *reinterpret_cast<float*>(im + 0x1a4);
            float mL = *reinterpret_cast<float*>(im + 0x1a8);
            float mT = *reinterpret_cast<float*>(im + 0x1ac);
            float mR = *reinterpret_cast<float*>(im + 0x1b0);
            float mB = *reinterpret_cast<float*>(im + 0x1b4);
            Log("  [%s] d=%d Image %s drawAs=%u size=%.1fx%.1f margin=[%.2f,%.2f,%.2f,%.2f] full=1",
                rootTag, depth, wName, drawAs, imgW, imgH, mL, mT, mR, mB);
        } else if ((depth <= 4 || inFullWidthCanvas) && (IsObjectA(widget, "Overlay") || IsObjectA(widget, "CanvasPanel") || IsObjectA(widget, "Border"))) {
            Log("  [%s] d=%d Container %s (%s) full=%d", rootTag, depth, wName, wClass, inFullWidthCanvas ? 1 : 0);
        }
    }

    // If this is a UPanelWidget (CanvasPanel, Overlay, SizeBox, ScaleBox, HBox, VBox, Border, etc.)
    if (!IsObjectA(widget, "PanelWidget")) return;

    const bool isCanvas = IsObjectA(widget, "CanvasPanel");
    const bool isFullContainer = isCanvas || IsObjectA(widget, "Overlay") ||
                                 IsObjectA(widget, "Border") || IsObjectA(widget, "SafeZone") ||
                                 IsObjectA(widget, "ScaleBox") || IsObjectA(widget, "SizeBox");

    auto* p = reinterpret_cast<uint8_t*>(widget);
    auto** slotsData = *reinterpret_cast<void***>(p + 0x178);
    int32_t slotsNum = *reinterpret_cast<int32_t*>(p + 0x180);
    if (!slotsData || slotsNum <= 0 || slotsNum > 256) return;

    for (int32_t i = 0; i < slotsNum; ++i) {
        void* slot = slotsData[i];
        if (!slot) continue;
        void* child = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(slot) + 0x30);
        if (!child) continue;

        bool childIsFullWidth = inFullWidthCanvas && isFullContainer;

        if (isCanvas && inFullWidthCanvas && IsObjectA(slot, "CanvasPanelSlot")) {
            auto* cs = reinterpret_cast<uint8_t*>(slot);
            FAnchorData layout = *reinterpret_cast<const FAnchorData*>(cs + 0x38);
            const uint8_t bAutoSize = *(cs + 0x78);

            char cName[96], cClass[96];
            GetUObjectName(child, cName, sizeof(cName));
            GetUObjectClassName(child, cClass, sizeof(cClass));

            const bool isLeftPinned  = Near(layout.AnchorsMinX, 0.0) && Near(layout.AnchorsMaxX, 0.0);
            const bool isCenterPin   = Near(layout.AnchorsMinX, 0.5) && Near(layout.AnchorsMaxX, 0.5);
            const bool isFullStretch = Near(layout.AnchorsMinX, 0.0) && Near(layout.AnchorsMaxX, 1.0);

            bool patched = false;
            const char* action = "keep";

            if (isLeftPinned) {
                const double L = layout.OffsetLeft;
                const double W = bAutoSize ? 0.0 : layout.OffsetRight;
                const double leftEdge  = L - layout.AlignmentX * W;
                const double rightEdge = leftEdge + W;
                const double centerX   = bAutoSize ? L : (leftEdge + rightEdge) * 0.5;

                // Case 1: Full-width 1920px frame/container accidentally left-anchored (0..1920)
                if (!bAutoSize && leftEdge >= -150.0 && leftEdge <= 150.0 && W >= 1780.0 && W <= 2150.0) {
                    layout.AnchorsMinX = 0.0;
                    layout.AnchorsMaxX = 1.0;
                    layout.OffsetLeft  = static_cast<float>(leftEdge);
                    layout.OffsetRight = static_cast<float>(1920.0 - rightEdge);
                    layout.AlignmentX  = 0.0;
                    patched = true;
                    action = "LEFT->STRETCH";
                    childIsFullWidth = true;
                }
                // Case 2: Centered element accidentally left-anchored (center around 960)
                else if (centerX >= 680.0 && centerX <= 1240.0 && leftEdge >= 180.0 && rightEdge <= 1740.0) {
                    layout.AnchorsMinX = 0.5;
                    layout.AnchorsMaxX = 0.5;
                    layout.OffsetLeft  = static_cast<float>(L - 960.0);
                    patched = true;
                    action = "LEFT->CENTER";
                    childIsFullWidth = false;
                }
                // Case 3: Right-side element accidentally left-anchored (past midpoint / near right edge)
                else if ((!bAutoSize && leftEdge > 1050.0) || (bAutoSize && L > 1150.0)) {
                    layout.AnchorsMinX = 1.0;
                    layout.AnchorsMaxX = 1.0;
                    layout.OffsetLeft  = static_cast<float>(L - 1920.0);
                    patched = true;
                    action = "LEFT->RIGHT";
                    childIsFullWidth = false;
                } else {
                    childIsFullWidth = false;
                }
            } else if (isCenterPin) {
                const double L = layout.OffsetLeft;
                const double W = bAutoSize ? 0.0 : layout.OffsetRight;
                const double leftEdge  = 960.0 + L - layout.AlignmentX * W;
                const double rightEdge = leftEdge + W;

                // Full-width 1920px frame/container center-anchored
                if (!bAutoSize && leftEdge >= -150.0 && leftEdge <= 150.0 && W >= 1780.0 && W <= 2150.0) {
                    layout.AnchorsMinX = 0.0;
                    layout.AnchorsMaxX = 1.0;
                    layout.OffsetLeft  = static_cast<float>(leftEdge);
                    layout.OffsetRight = static_cast<float>(1920.0 - rightEdge);
                    layout.AlignmentX  = 0.0;
                    patched = true;
                    action = "CENTER->STRETCH";
                    childIsFullWidth = true;
                }
                // Far-right edge element accidentally center-anchored (e.g. Lock In bar bleeding to/past x=1920)
                else if ((!bAutoSize && leftEdge >= 1080.0 && rightEdge >= 1760.0) || (bAutoSize && leftEdge >= 1500.0)) {
                    layout.AnchorsMinX = 1.0;
                    layout.AnchorsMaxX = 1.0;
                    layout.OffsetLeft  = static_cast<float>(L - 960.0);
                    patched = true;
                    action = "CENTER->RIGHT";
                    childIsFullWidth = false;
                }
                // Far-left edge element accidentally center-anchored
                else if ((!bAutoSize && rightEdge <= 840.0 && leftEdge <= 160.0) || (bAutoSize && leftEdge <= 420.0)) {
                    layout.AnchorsMinX = 0.0;
                    layout.AnchorsMaxX = 0.0;
                    layout.OffsetLeft  = static_cast<float>(L + 960.0);
                    patched = true;
                    action = "CENTER->LEFT";
                    childIsFullWidth = false;
                } else {
                    childIsFullWidth = false;
                }
            } else if (isFullStretch) {
                // Full-stretch [0..1] slots authored on 1920px with strongly asymmetric margins
                // (e.g. WB_Choise_C::Root_Hand_Right, Hand_R, Hand_L) stretch across the screen
                // and overlap center UI on 21:9. Convert them to left- or right-pinned slots
                // while preserving their exact 16:9 width and edge distance!
                const double origLeft   = layout.OffsetLeft;
                const double origRight  = 1920.0 - layout.OffsetRight;
                const double origWidth  = origRight - origLeft;
                const double origCenter = 0.5 * (origLeft + origRight);

                if (!bAutoSize && origWidth > 10.0 && origCenter >= 1320.0) {
                    layout.AnchorsMinX = 1.0;
                    layout.AnchorsMaxX = 1.0;
                    layout.AlignmentX  = 1.0;
                    layout.OffsetLeft  = static_cast<float>(-layout.OffsetRight);
                    layout.OffsetRight = static_cast<float>(origWidth);
                    patched = true;
                    action = "STRETCH->RIGHT";
                    childIsFullWidth = false;
                } else if (!bAutoSize && origWidth > 10.0 && origCenter <= 600.0) {
                    layout.AnchorsMinX = 0.0;
                    layout.AnchorsMaxX = 0.0;
                    layout.AlignmentX  = 0.0;
                    layout.OffsetLeft  = static_cast<float>(origLeft);
                    layout.OffsetRight = static_cast<float>(origWidth);
                    patched = true;
                    action = "STRETCH->LEFT";
                    childIsFullWidth = false;
                } else {
                    childIsFullWidth = true;
                }
            } else {
                childIsFullWidth = false;
            }

            if (patched || g_verboseLog) {
                Log("  [%s] d=%d CanvasSlot %-28s (%-22s) anc=[%.2f,%.2f..%.2f,%.2f] off=[%.1f,%.1f,%.1f,%.1f] al=[%.2f,%.2f] auto=%u -> %s",
                    rootTag, depth, cName, cClass,
                    layout.AnchorsMinX, layout.AnchorsMinY, layout.AnchorsMaxX, layout.AnchorsMaxY,
                    layout.OffsetLeft, layout.OffsetTop, layout.OffsetRight, layout.OffsetBottom,
                    layout.AlignmentX, layout.AlignmentY, bAutoSize, action);
            }

            if (patched && g_setCanvasLayout) {
                g_setCanvasLayout(slot, &layout);
            }
        } else if (inFullWidthCanvas && IsObjectA(slot, "OverlaySlot")) {
            auto* os = reinterpret_cast<uint8_t*>(slot);
            float padL = *reinterpret_cast<float*>(os + 0x40);
            float padT = *reinterpret_cast<float*>(os + 0x44);
            float padR = *reinterpret_cast<float*>(os + 0x48);
            float padB = *reinterpret_cast<float*>(os + 0x4c);
            uint8_t hAlign = *(os + 0x50);
            uint8_t vAlign = *(os + 0x51);
            char cName[96], cClass[96];
            GetUObjectName(child, cName, sizeof(cName));
            GetUObjectClassName(child, cClass, sizeof(cClass));

            bool ovPatched = false;
            const char* ovAction = "keep";
            if (strcmp(cClass, "WB_Common_Frame_C") == 0 && (hAlign != 0 || vAlign != 0)) {
                // The shared picture-frame widget nested in an Overlay (e.g. WB_DifficultySelect_C::
                // PanelOverlay) is left/top-aligned, so it sizes to its 1920x1080 desired size on the
                // left of the screen. Fill the slot so it spans the viewport like on the title screen.
                const uint8_t fill = 0; // HAlign_Fill / VAlign_Fill
                if (g_setOverlayHAlign && hAlign != 0) {
                    g_setOverlayHAlign(slot, &fill);
                    ovPatched = true;
                }
                if (g_setOverlayVAlign && vAlign != 0) {
                    g_setOverlayVAlign(slot, &fill);
                    ovPatched = true;
                }
                ovAction = "FRAME WIDGET->FILL";
            } else if (IsObjectA(child, "Image")) {
                auto* im = reinterpret_cast<uint8_t*>(child);
                float imgW = *reinterpret_cast<float*>(im + 0x1a0);
                float imgH = *reinterpret_cast<float*>(im + 0x1a4);
                if (imgW >= 1800.0f && imgW <= 2050.0f && imgH >= 1000.0f && imgH <= 1150.0f &&
                    (hAlign != 0 || vAlign != 0)) {
                    const uint8_t fill = 0; // HAlign_Fill / VAlign_Fill
                    if (g_setOverlayHAlign && hAlign != 0) {
                        g_setOverlayHAlign(slot, &fill);
                        hAlign = 0;
                        ovPatched = true;
                    }
                    if (g_setOverlayVAlign && vAlign != 0) {
                        g_setOverlayVAlign(slot, &fill);
                        vAlign = 0;
                        ovPatched = true;
                    }
                    ovAction = "OVERLAY->FILL";

                    // For hollow full-screen picture frames (WB_Common_Frame::Frame),
                    // use 9-slice Box draw mode so the vertical ornate borders stay crisp
                    // at 1:1 width without overlapping corner UI across any ultrawide aspect ratio.
                    if (strcmp(cName, "Frame") == 0 && *(im + 0x19c) == 3) {
                        void* resObj = *reinterpret_cast<void**>(im + 0x1b8);
                        if (resObj && IsObjectA(resObj, "Texture")) {
                            *(im + 0x19c) = 1; // ESlateBrushDrawType::Box
                            *reinterpret_cast<float*>(im + 0x1a8) = 0.075f; // Margin.Left  (144px)
                            *reinterpret_cast<float*>(im + 0x1ac) = 0.130f; // Margin.Top   (140px)
                            *reinterpret_cast<float*>(im + 0x1b0) = 0.075f; // Margin.Right (144px)
                            *reinterpret_cast<float*>(im + 0x1b4) = 0.130f; // Margin.Bottom(140px)
                            ovAction = "OVERLAY->FILL+9SLICE";
                            ovPatched = true;
                        }
                    }
                }
            }

            if (ovPatched || g_verboseLog) {
                Log("  [%s] d=%d OverlaySlot %-27s (%-22s) hAl=%u vAl=%u pad=[%.1f,%.1f,%.1f,%.1f] -> %s",
                    rootTag, depth, cName, cClass, hAlign, vAlign, padL, padT, padR, padB, ovAction);
            }
        } else if (g_verboseLog && inFullWidthCanvas && IsObjectA(slot, "BorderSlot")) {
            auto* bs = reinterpret_cast<uint8_t*>(slot);
            float padL = *reinterpret_cast<float*>(bs + 0x38);
            float padT = *reinterpret_cast<float*>(bs + 0x3c);
            float padR = *reinterpret_cast<float*>(bs + 0x40);
            float padB = *reinterpret_cast<float*>(bs + 0x44);
            uint8_t hAlign = *(bs + 0x48);
            uint8_t vAlign = *(bs + 0x49);
            char cName[96], cClass[96];
            GetUObjectName(child, cName, sizeof(cName));
            GetUObjectClassName(child, cClass, sizeof(cClass));
            Log("  [%s] d=%d BorderSlot  %-27s (%-22s) hAl=%u vAl=%u pad=[%.1f,%.1f,%.1f,%.1f]",
                rootTag, depth, cName, cClass, hAlign, vAlign, padL, padT, padR, padB);
        } else if (g_verboseLog && inFullWidthCanvas) {
            char sClass[64], cName[96], cClass[96];
            GetUObjectClassName(slot, sClass, sizeof(sClass));
            GetUObjectName(child, cName, sizeof(cName));
            GetUObjectClassName(child, cClass, sizeof(cClass));
            Log("  [%s] d=%d %-11s %-27s (%-22s)",
                rootTag, depth, sClass, cName, cClass);
        }

        FixWidgetTreeRecursive(child, rootTag, childIsFullWidth, depth + 1);
    }
}

static bool Hook_AddWidgetInternal(
    void* Subsys,
    void* Widget,
    void* Player,
    const FGameViewportWidgetSlot* Slot)
{
    if (!Widget || !Slot) {
        return g_origAddWidgetInternal(Subsys, Widget, Player, Slot);
    }

    char className[128] = {};
    GetUObjectClassName(Widget, className, sizeof(className));

    if (g_verboseLog) {
        int32_t vw = g_viewportW.load(std::memory_order_relaxed);
        int32_t vh = g_viewportH.load(std::memory_order_relaxed);
        Log("UI [NATIVE ULTRAWIDE] class=%s z=%d viewport=%dx%d", className, Slot->ZOrder, vw, vh);
    }

    // Always normalize broken 1920x1080 anchors and overlay alignments:
    // Every converted slot evaluates identically on 16:9 AND dynamically adapts to
    // any ultrawide aspect ratio (21:9, 24:10, 32:9, etc.), including multi-monitor
    // setups and runtime resolution/window-mode switches.
    FixWidgetTreeRecursive(Widget, className, true, 0);

    return g_origAddWidgetInternal(Subsys, Widget, Player, Slot);
}

// ============================================================================
// Apply all ultrawide patches
// ============================================================================
static void ApplyPatches(HMODULE selfMod) {
    LogOpen(selfMod);
    Log("Drunken Goddess Reflux (PUKEY_GODDESS_SHOT_TRICK) Ultrawide Patch initializing...");

    HMODULE mainMod = GetModuleHandleW(nullptr);
    if (!mainMod) {
        Log("ERROR: GetModuleHandleW(nullptr) failed");
        return;
    }

    uint8_t* textBase = nullptr;
    size_t textSize = 0;
    uintptr_t imageEnd = 0;
    if (!GetTextSection(mainMod, textBase, textSize, imageEnd)) {
        Log("ERROR: Could not locate .text section");
        return;
    }
    Log("Main module base=%p .text=%p size=0x%zx", mainMod, textBase, textSize);

    // ------------------------------------------------------------------------
    // Patch 1: ABCS_GameplayCamerasPlayerCameraManager::DoUpdateCamera
    //   Change `or dword ptr [rbp+0x38], 1` (sets bConstrainAspectRatio)
    //   to     `and dword ptr [rbp+0x38], ~1` (clears bConstrainAspectRatio)
    //   while preserving ViewInfo.AspectRatio = LetterboxAspectRatio (16/9).
    // ------------------------------------------------------------------------
    {
        static const int16_t pat[] = {
            0x44, 0x38, 0xBF, 0xA4, 0x29, 0x00, 0x00,
            0x74, 0x19,
            0xF3, 0x0F, 0x10, 0x87, 0xA8, 0x29, 0x00, 0x00,
            0x41, 0x0F, 0x2F, 0xC3,
            0x76, 0x0B,
            0x83, 0x4D, 0x38, 0x01,
            0xF3, 0x0F, 0x11, 0x45, 0x2C
        };
        uint8_t* hit = FindPattern(textBase, textSize, pat, sizeof(pat) / sizeof(pat[0]));
        if (hit) {
            const uint8_t repl[] = { 0x83, 0x65, 0x38, 0xFE }; // and dword ptr [rbp+0x38], -2
            if (PatchBytes(hit + 23, repl, sizeof(repl))) {
                Log("Patch 1 OK: ABCS_GameplayCamerasPlayerCameraManager letterbox disabled at %p", hit + 23);
            } else {
                Log("Patch 1 FAIL: VirtualProtect failed at %p", hit + 23);
            }
        } else {
            Log("Patch 1 WARN: Pattern not found");
        }
    }

    // ------------------------------------------------------------------------
    // Patch 2: ULocalPlayer::GetProjectionData -> CalculateProjectionMatrixGivenView
    //   Redirects the call via a nearby trampoline to enforce Hor+ (MaintainYFOV)
    //   and unconstrained aspect ratio on all ultrawide (>16:9) viewports.
    // ------------------------------------------------------------------------
    {
        static const int16_t pat[] = {
            0x41, 0x0F, 0xB6, 0x96, 0xB8, 0x00, 0x00, 0x00,
            0x48, 0x8D, 0x8D, 0x10, 0x01, 0x00, 0x00,
            0x4C, 0x8B, 0xCE,
            0x4D, 0x8B, 0xC7,
            0xE8, -1, -1, -1, -1
        };
        uint8_t* hit = FindPattern(textBase, textSize, pat, sizeof(pat) / sizeof(pat[0]));
        if (hit) {
            uint8_t* callSite = hit + 21;
            int32_t origRel = 0;
            memcpy(&origRel, callSite + 1, 4);
            uintptr_t nextRip = reinterpret_cast<uintptr_t>(callSite) + 5;
            g_origCalcProj = reinterpret_cast<CalcProjFn>(nextRip + origRel);

            void* tramp = AllocNear(nextRip, 64);
            if (tramp) {
                uint8_t stub[14] = { 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00 };
                uintptr_t fnAddr = reinterpret_cast<uintptr_t>(&Hook_CalculateProjectionMatrixGivenView);
                memcpy(stub + 6, &fnAddr, 8);
                memcpy(tramp, stub, sizeof(stub));
                FlushInstructionCache(GetCurrentProcess(), tramp, sizeof(stub));

                int32_t newRel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(tramp) - nextRip);
                if (PatchBytes(callSite + 1, reinterpret_cast<const uint8_t*>(&newRel), 4)) {
                    Log("Patch 2 OK: ULocalPlayer::GetProjectionData hooked at %p -> tramp %p (orig %p)",
                        callSite, tramp, g_origCalcProj);
                } else {
                    Log("Patch 2 FAIL: PatchBytes failed at %p", callSite + 1);
                }
            } else {
                Log("Patch 2 FAIL: AllocNear failed");
            }
        } else {
            Log("Patch 2 WARN: Pattern not found");
        }
    }

    // ------------------------------------------------------------------------
    // Patch 3: UBCS_ScreenEffectWidget::NativeTick
    //   Expands GlowFrameSlot from centered 16:9 box to full viewport (w, h).
    // ------------------------------------------------------------------------
    {
        static const int16_t pat[] = {
            0x41, 0x0F, 0x28, 0xF3,
            0xF2, 0x44, 0x0F, 0x11, 0x5C, 0x24, 0x30,
            0xF2, 0x0F, 0x59, 0x35, -1, -1, -1, -1,
            0x41, 0x0F, 0x28, 0xC3,
            0xF2, 0x44, 0x0F, 0x11, 0x64, 0x24, 0x38,
            0xF2, 0x41, 0x0F, 0x5D, 0xF4,
            0x0F, 0x28, 0xFE,
            0xF2, 0x0F, 0x59, 0x3D, -1, -1, -1, -1
        };
        uint8_t* hit = FindPattern(textBase, textSize, pat, sizeof(pat) / sizeof(pat[0]));
        if (hit) {
            const uint8_t repl1[] = { 0x41, 0x0F, 0x28, 0xF4, 0x90, 0x90, 0x90, 0x90 }; // movaps xmm6, xmm12
            const uint8_t repl2[] = { 0x41, 0x0F, 0x28, 0xFB, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 }; // movaps xmm7, xmm11
            bool ok1 = PatchBytes(hit + 11, repl1, sizeof(repl1));
            bool ok2 = PatchBytes(hit + 35, repl2, sizeof(repl2));
            Log("Patch 3 %s: UBCS_ScreenEffectWidget::NativeTick at %p", (ok1 && ok2) ? "OK" : "FAIL", hit);
        } else {
            Log("Patch 3 WARN: Pattern not found");
        }
    }

    // ------------------------------------------------------------------------
    // Patch 4: UBCS_ScreenEffectWidget glow placement helper
    //   Maps normalized glow coordinates to full viewport width & height.
    // ------------------------------------------------------------------------
    {
        static const int16_t pat[] = {
            0x0F, 0x28, 0xF5,
            0xF2, 0x0F, 0x59, 0x35, -1, -1, -1, -1,
            0x0F, 0x29, 0x3C, 0x24,
            0x0F, 0x28, 0xFB,
            0xF2, 0x0F, 0x10, 0x1D, -1, -1, -1, -1,
            0xF2, 0x0F, 0x5D, 0xF1,
            0xF2, 0x0F, 0x5C, 0xCE,
            0x0F, 0x28, 0xD6,
            0xF2, 0x41, 0x0F, 0x59, 0x50, 0x08,
            0x0F, 0x28, 0xE6,
            0xF2, 0x0F, 0x59, 0x25, -1, -1, -1, -1
        };
        uint8_t* hit = FindPattern(textBase, textSize, pat, sizeof(pat) / sizeof(pat[0]));
        if (hit) {
            const uint8_t repl1[] = { 0x0F, 0x28, 0xF1, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 }; // movaps xmm6, xmm1
            const uint8_t repl2[] = { 0x0F, 0x28, 0xE5, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 }; // movaps xmm4, xmm5
            bool ok1 = PatchBytes(hit + 0,  repl1, sizeof(repl1));
            bool ok2 = PatchBytes(hit + 43, repl2, sizeof(repl2));
            Log("Patch 4 %s: UBCS_ScreenEffectWidget helper at %p", (ok1 && ok2) ? "OK" : "FAIL", hit);
        } else {
            Log("Patch 4 WARN: Pattern not found");
        }
    }

    // ------------------------------------------------------------------------
    // Patch 5: UGameViewportSubsystem::AddWidgetInternal
    //   Fixes 1920x1080-hardcoded UMG canvas anchors and overlay alignments so
    //   menus and in-game HUD scale natively across any ultrawide aspect ratio.
    // ------------------------------------------------------------------------
    {
        static const int16_t pat[] = {
            0x48, 0x89, 0x4C, 0x24, 0x08,
            0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56,
            0x48, 0x8D, 0xAC, 0x24, 0x28, 0xFD, 0xFF, 0xFF,
            0x48, 0x81, 0xEC, 0xD8, 0x03, 0x00, 0x00,
            0x49, 0x8B, 0xF1, 0x4D, 0x8B, 0xE8, 0x4C, 0x8B, 0xE2, 0x4C, 0x8B
        };
        uint8_t* hit = FindPattern(textBase, textSize, pat, sizeof(pat) / sizeof(pat[0]));
        if (hit) {
            // Find UCanvasPanelSlot::SetLayout
            static const int16_t setLayoutPat[] = {
                0x48, 0x89, 0x5C, 0x24, 0x10, 0x55, 0x48, 0x8B, 0xEC, 0x48, 0x83, 0xEC, 0x60,
                0x0F, 0x10, 0x02, 0x48, 0x8B, 0xD9, 0x0F, 0x11, 0x41, 0x38,
                0x0F, 0x10, 0x4A, 0x10, 0x0F, 0x11, 0x49, 0x48,
                0x0F, 0x10, 0x42, 0x20, 0x0F, 0x11, 0x41, 0x58,
                0x0F, 0x10, 0x4A, 0x30, 0x0F, 0x11, 0x49, 0x68, 0x48, 0x8B, 0x89
            };
            uint8_t* setLayoutHit = FindPattern(textBase, textSize, setLayoutPat, sizeof(setLayoutPat) / sizeof(setLayoutPat[0]));
            if (setLayoutHit) {
                g_setCanvasLayout = reinterpret_cast<SetLayoutFn>(setLayoutHit);
            }

            // Find UOverlaySlot::HorizontalAlignment setter wrapper
            static const int16_t setOverlayHAlignPat[] = {
                0x44, 0x0F, 0xB6, 0x02, 0x48, 0x8B, 0x51, 0x38, 0x44, 0x88, 0x41, 0x50,
                0x48, 0x85, 0xD2, 0x74, 0x1D, 0x44, 0x39, 0x42, 0x38, 0x48, 0x8D, 0x42, 0x38
            };
            if (uint8_t* h = FindPattern(textBase, textSize, setOverlayHAlignPat, sizeof(setOverlayHAlignPat) / sizeof(setOverlayHAlignPat[0]))) {
                g_setOverlayHAlign = reinterpret_cast<SetU8PropFn>(h);
            }

            // Find UOverlaySlot::VerticalAlignment setter wrapper
            static const int16_t setOverlayVAlignPat[] = {
                0x0F, 0xB6, 0x02, 0x88, 0x41, 0x51, 0x48, 0x8B, 0x49, 0x38, 0x48, 0x85,
                0xC9, 0x74, 0x0F, 0x39, 0x41, 0x3C, 0x74, 0x0A, 0xB2, 0x01, 0x89, 0x41
            };
            if (uint8_t* h = FindPattern(textBase, textSize, setOverlayVAlignPat, sizeof(setOverlayVAlignPat) / sizeof(setOverlayVAlignPat[0]))) {
                g_setOverlayVAlign = reinterpret_cast<SetU8PropFn>(h);
            }

            // Resolve FName::ToString (+0x8a) and FMemory::Free (+0x35a) from AddWidgetInternal itself
            if (hit[0x8a] == 0xE8) {
                int32_t rel = 0;
                memcpy(&rel, hit + 0x8a + 1, 4);
                g_fnameToString = reinterpret_cast<FNameToStringFn>(hit + 0x8a + 5 + rel);
            }
            if (hit[0x35a] == 0xE8) {
                int32_t rel = 0;
                memcpy(&rel, hit + 0x35a + 1, 4);
                g_fmemoryFree = reinterpret_cast<FMemoryFreeFn>(hit + 0x35a + 5 + rel);
            }

            uintptr_t nextRip = reinterpret_cast<uintptr_t>(hit) + 5;
            uint8_t* tramp = reinterpret_cast<uint8_t*>(AllocNear(nextRip, 128));
            if (tramp) {
                // [tramp + 0x00]: jmp Hook_AddWidgetInternal
                uint8_t jmpHook[14] = { 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00 };
                uintptr_t hookAddr = reinterpret_cast<uintptr_t>(&Hook_AddWidgetInternal);
                memcpy(jmpHook + 6, &hookAddr, 8);
                memcpy(tramp, jmpHook, sizeof(jmpHook));

                // [tramp + 0x20]: stolen 5-byte `mov [rsp+8], rcx` + jmp (hit + 5)
                uint8_t origBridge[19] = { 0x48, 0x89, 0x4C, 0x24, 0x08, 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00 };
                memcpy(origBridge + 11, &nextRip, 8);
                memcpy(tramp + 0x20, origBridge, sizeof(origBridge));
                FlushInstructionCache(GetCurrentProcess(), tramp, 64);

                g_origAddWidgetInternal = reinterpret_cast<AddWidgetInternalFn>(tramp + 0x20);

                // Patch 5 bytes at hit: `jmp rel32` to tramp
                uint8_t jmpRel[5] = { 0xE9 };
                int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(tramp) - nextRip);
                memcpy(jmpRel + 1, &rel, 4);
                if (PatchBytes(hit, jmpRel, sizeof(jmpRel))) {
                    Log("Patch 5 OK: UGameViewportSubsystem::AddWidgetInternal hooked at %p -> tramp %p (SetLayout=%p OvHAl=%p OvVAl=%p FName=%p Free=%p)",
                        hit, tramp, reinterpret_cast<void*>(g_setCanvasLayout),
                        reinterpret_cast<void*>(g_setOverlayHAlign), reinterpret_cast<void*>(g_setOverlayVAlign),
                        reinterpret_cast<void*>(g_fnameToString), reinterpret_cast<void*>(g_fmemoryFree));
                } else {
                    Log("Patch 5 FAIL: PatchBytes failed at %p", hit);
                }
            } else {
                Log("Patch 5 FAIL: AllocNear failed");
            }
        } else {
            Log("Patch 5 WARN: Pattern not found");
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        ApplyPatches(hModule);
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_logFile) {
            fclose(g_logFile);
            g_logFile = nullptr;
        }
    }
    return TRUE;
}
