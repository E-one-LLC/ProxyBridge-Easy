// test_simple_mode.c - verifies Simple Mode presets, protocol adaptation (HTTP -> TCP),
// automatic rule writing, proxy config reuse, and replace-existing behavior.
#define wWinMain pb_real_wWinMain
#include "../gui/main.c"
#undef wWinMain
#include "pbtest.h"

static UINT32 g_nextCfgNative = 100;
static UINT32 g_nextRuleNative = 500;
static int    g_deletedRules = 0;

static UINT32 StubAddCfg(PBProxyType t, const char* h, unsigned short p, const char* u, const char* pw, BOOL sd)
{
    (void)t; (void)h; (void)p; (void)u; (void)pw; (void)sd;
    return ++g_nextCfgNative;
}
static BOOL StubEditCfg(UINT32 id, PBProxyType t, const char* h, unsigned short p, const char* u, const char* pw, BOOL sd)
{
    (void)id; (void)t; (void)h; (void)p; (void)u; (void)pw; (void)sd;
    return TRUE;
}
static UINT32 StubAddRule(const char* pr, const char* ip, const char* pt, const char* dm,
                          PBRuleProtocol proto, PBRuleAction act, UINT32 cfg, BOOL loc)
{
    (void)pr; (void)ip; (void)pt; (void)dm; (void)proto; (void)act; (void)cfg; (void)loc;
    return ++g_nextRuleNative;
}
static BOOL StubEditRule(UINT32 id, const char* pr, const char* ip, const char* pt, const char* dm,
                         PBRuleProtocol proto, PBRuleAction act, UINT32 cfg, BOOL loc)
{
    (void)id; (void)pr; (void)ip; (void)pt; (void)dm; (void)proto; (void)act; (void)cfg; (void)loc;
    return TRUE;
}
static BOOL StubDelRule(UINT32 id)   { (void)id; g_deletedRules++; return TRUE; }
static BOOL StubEnableRule(UINT32 id){ (void)id; return TRUE; }
static BOOL StubDisableRule(UINT32 id){ (void)id; return TRUE; }
static void StubSetEnabled(BOOL v)   { (void)v; }

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR cmd, int show)
{
    (void)hInst; (void)hPrev; (void)cmd; (void)show;
    setvbuf(stdout, NULL, _IONBF, 0);

    wchar_t tmp[MAX_PATH]; GetTempPathW(MAX_PATH, tmp);
    wchar_t sub[64]; _snwprintf_s(sub, 64, _TRUNCATE, L"pbtest_simple_%lu", GetCurrentProcessId());
    wcscat_s(tmp, MAX_PATH, sub);
    CreateDirectoryW(tmp, NULL);
    SetEnvironmentVariableW(L"APPDATA", tmp);

    wcscpy_s(g_activeProfile, PB_NAME_MAX, L"simpletest");
    PB_ProfileDefaults(&g_profile, L"simpletest");
    g_api.AddProxyConfig = StubAddCfg;
    g_api.EditProxyConfig = StubEditCfg;
    g_api.AddRule = StubAddRule;
    g_api.EditRule = StubEditRule;
    g_api.DeleteRule = StubDelRule;
    g_api.EnableRule = StubEnableRule;
    g_api.DisableRule = StubDisableRule;
    g_api.SetEnabled = StubSetEnabled;

    /* 1. Every preset has non-empty fields and valid protocol */
    CHECK(SIMPLE_PRESET_COUNT >= 10);
    for (int i = 0; i < SIMPLE_PRESET_COUNT; i++)
    {
        const SimpleAppPreset* p = &g_simplePresets[i];
        CHECK(p->id && p->id[0]);
        CHECK(p->nameEn && p->nameEn[0] && p->nameZh && p->nameZh[0]);
        CHECK(p->procs && p->procs[0]);
        CHECK(p->hosts && p->hosts[0] && p->ports && p->ports[0]);
        CHECK(_wcsicmp(p->proto, L"TCP") == 0 || _wcsicmp(p->proto, L"UDP") == 0 || _wcsicmp(p->proto, L"BOTH") == 0);
    }

    /* 2. Protocol adaptation: BOTH stays BOTH for SOCKS5, narrows to TCP for HTTP */
    CHECK(_wcsicmp(SimpleEffectiveProto(L"BOTH", SM_EGRESS_SOCKS5), L"BOTH") == 0);
    CHECK(_wcsicmp(SimpleEffectiveProto(L"BOTH", SM_EGRESS_HTTP),   L"TCP")  == 0);
    CHECK(_wcsicmp(SimpleEffectiveProto(L"TCP",  SM_EGRESS_SOCKS5), L"TCP")  == 0);

    /* 3. Apply 2 presets + 1 custom app over SOCKS5 */
    SimpleWizardState st; ZeroMemory(&st, sizeof(st));
    st.checked[0] = TRUE; // Chrome (BOTH)
    st.checked[5] = TRUE; // Steam (BOTH)
    lstrcpynW(st.customApps, L"myapp.exe; helper.exe", ARRAYSIZE(st.customApps));
    st.egressType = SM_EGRESS_SOCKS5;
    lstrcpynW(st.host, L"127.0.0.1", ARRAYSIZE(st.host));
    lstrcpynW(st.port, L"7890", ARRAYSIZE(st.port));
    st.sendDomain = TRUE;
    st.replaceExisting = TRUE;

    int written = SimpleModeApply(&st);
    CHECK(written == 3);
    CHECK(g_profile.cfgCount == 1);
    CHECK(_wcsicmp(g_profile.cfg[0].type, L"SOCKS5") == 0);
    CHECK(g_profile.ruleCount == 3);
    CHECK(_wcsicmp(g_profile.rule[0].proto, L"BOTH") == 0);
    CHECK(_wcsicmp(g_profile.rule[0].action, L"PROXY") == 0);
    CHECK(g_profile.rule[0].cfgStoredId == g_profile.cfg[0].storedId);

    /* 4. Re-apply with HTTP + replaceExisting: old 3 Simple rules replaced, HTTP forces TCP */
    st.checked[5] = FALSE;
    st.customApps[0] = 0;
    st.egressType = SM_EGRESS_HTTP;
    lstrcpynW(st.port, L"7891", ARRAYSIZE(st.port));
    written = SimpleModeApply(&st);
    CHECK(written == 1);
    CHECK(g_deletedRules == 3);
    CHECK(g_profile.ruleCount == 1);
    CHECK(_wcsicmp(g_profile.rule[0].proto, L"TCP") == 0);
    CHECK(g_profile.cfgCount == 2);

    /* 5. Re-apply DIRECT egress: no new proxy config added, action is DIRECT */
    st.egressType = SM_EGRESS_DIRECT;
    written = SimpleModeApply(&st);
    CHECK(written == 1);
    CHECK(g_profile.cfgCount == 2);
    CHECK(_wcsicmp(g_profile.rule[0].action, L"DIRECT") == 0);

    printf("test_simple_mode: ALL PASSED\n");
    return 0;
}
