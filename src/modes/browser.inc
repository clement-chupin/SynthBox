// The shared file browser (moved out of dj.inc on 2026-12-06: DJ, SLICER and SAMPL / MICRO use it): one folder's audio files and
// sub-folders, folders first, by name; ".." first outside the root. Included before micro.inc.
// the browser: the folder's entries (PSRAM: 160 x 40), folders first
#define DJ_BR_MAX 160
static char    (*s_djBr)[40] = nullptr;
static bool    s_djBrDir[DJ_BR_MAX];
static int     s_djBrN = 0, s_djBrCur = 0, s_djBrTop = 0;
static char    s_djPath[96] = "/";

// ---- the browser ----
static void djBrowse(const char* path) {
    if (!s_djBr && !(s_djBr = (char (*)[40])smpBigAlloc(DJ_BR_MAX * 40))) return;
    snprintf(s_djPath, sizeof s_djPath, "%s", path && path[0] ? path : "/");
    s_djBrN = 0; s_djBrCur = 0; s_djBrTop = 0;
    if (!sdReady) return;
    File dir = SD.open(s_djPath);
    if (!dir || !dir.isDirectory()) { snprintf(s_djPath, sizeof s_djPath, "/"); dir = SD.open("/"); if (!dir) return; }
    const int base = strcmp(s_djPath, "/") ? 1 : 0;   // ".." first, outside the root (2026-12-04, the owner: "garder la case ../")
    if (base) { snprintf(s_djBr[0], 40, ".."); s_djBrDir[0] = true; s_djBrN = 1; }
    bool isDir = false;
    for (String full = dir.getNextFileName(&isDir); full.length() && s_djBrN < DJ_BR_MAX; full = dir.getNextFileName(&isDir)) {
        const char* nm = strrchr(full.c_str(), '/'); nm = nm ? nm + 1 : full.c_str();
        if (nm[0] == '.' || (!isDir && !isAudioFile(nm)) || (isDir && !strncasecmp(nm, "grv", 3))) continue;
        snprintf(s_djBr[s_djBrN], 40, "%s", nm);
        s_djBrDir[s_djBrN++] = isDir;
    }
    dir.close();
    for (int i = base + 1; i < s_djBrN; i++)         // folders first, then by name (".." stays first)
        for (int j = i; j > base; j--) {
            const bool sw = s_djBrDir[j] != s_djBrDir[j - 1] ? s_djBrDir[j] : strcasecmp(s_djBr[j], s_djBr[j - 1]) < 0;
            if (!sw) break;
            char t[40]; memcpy(t, s_djBr[j], 40); memcpy(s_djBr[j], s_djBr[j - 1], 40); memcpy(s_djBr[j - 1], t, 40);
            const bool b = s_djBrDir[j]; s_djBrDir[j] = s_djBrDir[j - 1]; s_djBrDir[j - 1] = b;
        }
}
static void djBrowseFirst(const char* path) {     // a folder, the cursor on its first sound
    djBrowse(path);
    for (int i = 0; i < s_djBrN; i++) if (!s_djBrDir[i]) { s_djBrCur = i; if (i >= 12) s_djBrTop = i - 11; break; }
}
static void djBrowseUp() {
    char p[96]; snprintf(p, sizeof p, "%s", s_djPath);
    size_t n = strlen(p);
    if (n > 1 && p[n - 1] == '/') p[--n] = 0;
    char* sl = strrchr(p, '/');
    if (!sl) { djBrowse("/"); return; }
    char last[40]; snprintf(last, sizeof last, "%s", sl + 1);
    if (sl == p) p[1] = 0; else *sl = 0;
    djBrowse(p);
    for (int i = 0; i < s_djBrN; i++) if (!strcmp(s_djBr[i], last)) { s_djBrCur = i; break; }   // (back on the folder left)
}
static void djBrowseMove(int d) {
    if (!s_djBrN) return;
    s_djBrCur = constrain(s_djBrCur + d, 0, s_djBrN - 1);
    if (s_djBrCur < s_djBrTop) s_djBrTop = s_djBrCur;
    if (s_djBrCur >= s_djBrTop + 12) s_djBrTop = s_djBrCur - 11;
}
static bool djEntryPath(char* out, size_t n) {
    if (!s_djBrN || s_djBrCur >= s_djBrN) return false;
    snprintf(out, n, "%s%s%s", s_djPath, s_djPath[strlen(s_djPath) - 1] == '/' ? "" : "/", s_djBr[s_djBrCur]);
    return true;
}
static void djOpen() {                            // a folder: into it
    char p[96];
    if (!djEntryPath(p, sizeof p)) return;
    if (!strcmp(s_djBr[s_djBrCur], "..")) { djBrowseUp(); return; }
    if (s_djBrDir[s_djBrCur]) djBrowse(p);
}
