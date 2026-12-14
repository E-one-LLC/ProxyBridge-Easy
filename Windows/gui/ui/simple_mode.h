// ui/simple_mode.h - Simple Mode (2-step wizard) for ProxyBridge Windows GUI.
//
// Step 1 (IDD_SIMPLE_APPS):  Select programs to proxy (recommended high-frequency presets
//                            with process lists + auto-written rule previews, plus Running/Browse/custom).
// Step 2 (IDD_SIMPLE_PROXY): Enter proxy address, port, egress type (SOCKS5 / HTTP / Direct / Block),
//                            optional auth & DNS resolution, test proxy, and apply rules automatically.
//
// Unity-build include: pulled into main.c after ui/dialogs.h so it shares PBProfile, g_profile,
// g_api, T(), DarkListView, InitDarkMode, AppList, ProcPickDlgProc, BrowseExecutables, CheckerDlgProc.
#ifndef PB_UI_SIMPLE_MODE_H
#define PB_UI_SIMPLE_MODE_H

#define SIMPLE_RULE_PREFIX L"[Simple] "

typedef enum {
    SM_EGRESS_SOCKS5 = 0,
    SM_EGRESS_HTTP   = 1,
    SM_EGRESS_DIRECT = 2,
    SM_EGRESS_BLOCK  = 3
} SimpleEgressType;

typedef struct {
    const wchar_t* id;       // stable identifier
    const wchar_t* nameEn;
    const wchar_t* nameZh;
    const wchar_t* catEn;
    const wchar_t* catZh;
    const wchar_t* procs;    // "; "-separated executable names matched by the rule
    const wchar_t* hosts;    // target hosts ("*" = all)
    const wchar_t* ports;    // target ports ("*" = all)
    const wchar_t* proto;    // "BOTH" | "TCP" | "UDP"
    const wchar_t* descEn;   // explains included processes and rule behavior
    const wchar_t* descZh;
} SimpleAppPreset;

// Curated high-frequency Windows programs with multi-process coverage and recommended rules.
static const SimpleAppPreset g_simplePresets[] = {
    // ── AI Tools (Windows Desktop & Agent/IDE) ───────────────────────────────
    {
        L"antigravity",
        L"Google Antigravity", L"Google Antigravity",
        L"AI Tools", L"AI 工具",
        L"Antigravity.exe; language_server.exe; language_server_windows_x64.exe; agy.exe",
        L"*", L"*", L"BOTH",
        L"Covers Google Antigravity Agent Hub, embedded language server, and agy CLI over TCP+UDP.",
        L"包含 Google Antigravity 主程序、内置 language_server 后台服务及 agy 命令行。默认 TCP+UDP。"
    },
    {
        L"antigravity_ide",
        L"Antigravity IDE", L"Antigravity IDE",
        L"AI Tools", L"AI 工具",
        L"Antigravity IDE.exe; language_server.exe; language_server_windows_x64.exe",
        L"*", L"*", L"BOTH",
        L"Covers Google Antigravity IDE editor and its language server processes over TCP+UDP.",
        L"包含 Antigravity IDE 编辑器主程序与 language_server 语言服务进程。默认 TCP+UDP。"
    },
    {
        L"gemini",
        L"Google Gemini", L"Google Gemini 桌面版",
        L"AI Tools", L"AI 工具",
        L"Gemini.exe",
        L"*", L"*", L"BOTH",
        L"Routes the official Google Gemini Windows desktop app over TCP+UDP (supports HTTP/3 and streaming).",
        L"代理官方 Google Gemini Windows 桌面客户端。默认 TCP+UDP，兼容流式响应与 HTTP/3。"
    },
    {
        L"chatgpt",
        L"ChatGPT / Codex", L"ChatGPT / Codex 桌面版",
        L"AI Tools", L"AI 工具",
        L"ChatGPT.exe; codex.exe; codex-command-runner.exe",
        L"*", L"*", L"BOTH",
        L"Covers official ChatGPT for Windows and OpenAI Codex desktop/CLI processes over TCP+UDP.",
        L"包含 ChatGPT Windows 桌面端及 OpenAI Codex 伴随进程。默认 TCP+UDP，支持语音与流式对话。"
    },
    {
        L"claude",
        L"Claude / Claude Code", L"Claude 桌面版 / Claude Code",
        L"AI Tools", L"AI 工具",
        L"Claude.exe",
        L"*", L"*", L"BOTH",
        L"Covers Anthropic Claude Desktop and Claude Code CLI (claude.exe) on Windows.",
        L"覆盖 Anthropic Claude Windows 桌面端与 Claude Code 命令行（进程匹配不区分大小写）。默认 TCP+UDP。"
    },
    {
        L"cursor",
        L"Cursor IDE", L"Cursor AI 编辑器",
        L"AI Tools", L"AI 工具",
        L"Cursor.exe",
        L"*", L"*", L"TCP",
        L"Routes Cursor editor and its AI model requests through the proxy over TCP.",
        L"代理 Cursor 主程序及 AI 模型接口请求。默认 TCP。"
    },
    {
        L"windsurf",
        L"Windsurf IDE", L"Windsurf AI 编辑器",
        L"AI Tools", L"AI 工具",
        L"Windsurf.exe; language_server_windows_x64.exe",
        L"*", L"*", L"TCP",
        L"Covers Windsurf AI IDE and its Cascade language server backend over TCP.",
        L"包含 Windsurf 主程序与 Cascade 后台语言服务进程。默认 TCP。"
    },
    {
        L"trae",
        L"Trae IDE", L"Trae AI 编辑器",
        L"AI Tools", L"AI 工具",
        L"Trae.exe",
        L"*", L"*", L"TCP",
        L"Routes Trae AI IDE and its model/extension network requests over TCP.",
        L"代理 Trae AI 编辑器主程序与模型接口请求。默认 TCP。"
    },
    {
        L"perplexity",
        L"Perplexity Desktop", L"Perplexity AI 桌面版",
        L"AI Tools", L"AI 工具",
        L"Perplexity AI.exe; Perplexity.exe",
        L"*", L"*", L"BOTH",
        L"Covers Perplexity Windows desktop app for AI search and research over TCP+UDP.",
        L"包含 Perplexity Windows 桌面端主进程，覆盖 AI 搜索与深度研究请求。默认 TCP+UDP。"
    },
    {
        L"cherrystudio",
        L"Cherry Studio", L"Cherry Studio AI 客户端",
        L"AI Tools", L"AI 工具",
        L"Cherry Studio.exe",
        L"*", L"*", L"TCP",
        L"Routes Cherry Studio multi-model desktop client API requests through the proxy over TCP.",
        L"代理 Cherry Studio 多模型聚合客户端的 API 请求（OpenAI/Gemini/Claude/OpenRouter 等）。默认 TCP。"
    },
    {
        L"lmstudio",
        L"LM Studio", L"LM Studio 本地模型",
        L"AI Tools", L"AI 工具",
        L"LM Studio.exe",
        L"*", L"*", L"TCP",
        L"Routes LM Studio model discovery and Hugging Face downloads through the proxy over TCP.",
        L"代理 LM Studio 模型检索与 Hugging Face 权重下载。默认 TCP。"
    },
    {
        L"ollama",
        L"Ollama", L"Ollama 本地模型",
        L"AI Tools", L"AI 工具",
        L"ollama.exe; ollama app.exe",
        L"*", L"*", L"TCP",
        L"Covers Ollama tray app and CLI daemon for pulling models from the registry over TCP.",
        L"包含 Ollama 托盘程序与命令行服务，加速模型拉取（ollama pull）。默认 TCP。"
    },
    {
        L"poe",
        L"Poe Desktop", L"Poe AI 桌面版",
        L"AI Tools", L"AI 工具",
        L"Poe.exe",
        L"*", L"*", L"TCP",
        L"Routes Poe Windows desktop client traffic over TCP.",
        L"代理 Poe Windows 桌面端连接与多模型对话。默认 TCP。"
    },
    {
        L"notion",
        L"Notion / Notion AI", L"Notion / Notion AI",
        L"AI Tools", L"AI 工具",
        L"Notion.exe",
        L"*", L"*", L"TCP",
        L"Routes Notion desktop app and Notion AI sync requests over TCP.",
        L"代理 Notion Windows 桌面端同步与 Notion AI 请求。默认 TCP。"
    },
    {
        L"chrome",
        L"Google Chrome", L"Google Chrome 浏览器",
        L"Browser", L"浏览器",
        L"chrome.exe; GoogleUpdate.exe",
        L"*", L"*", L"BOTH",
        L"Covers browser tabs and Google updater. Uses TCP+UDP so HTTPS and QUIC/HTTP3 both go through SOCKS5.",
        L"包含浏览器主程序与更新进程。默认 TCP+UDP，兼容 HTTPS 与 QUIC/HTTP3（HTTP 代理时自动回落 TCP）。"
    },
    {
        L"edge",
        L"Microsoft Edge", L"Microsoft Edge 浏览器",
        L"Browser", L"浏览器",
        L"msedge.exe; msedgewebview2.exe",
        L"*", L"*", L"BOTH",
        L"Covers Edge browser and WebView2 components. Uses TCP+UDP for web and QUIC traffic.",
        L"包含 Edge 主程序与 WebView2 组件。默认 TCP+UDP，同时覆盖常规网页与 QUIC 流量。"
    },
    {
        L"firefox",
        L"Mozilla Firefox", L"Mozilla Firefox 火狐浏览器",
        L"Browser", L"浏览器",
        L"firefox.exe",
        L"*", L"*", L"BOTH",
        L"Routes Firefox browser traffic over TCP+UDP (including HTTP/3).",
        L"代理 Firefox 全部网络连接，默认 TCP+UDP（支持 HTTP/3）。"
    },
    {
        L"telegram",
        L"Telegram Desktop", L"Telegram 桌面版",
        L"Messaging", L"即时通讯",
        L"Telegram.exe; Updater.exe",
        L"*", L"*", L"BOTH",
        L"Covers Telegram client and auto-updater. TCP+UDP supports messaging, media, and voice calls.",
        L"包含 Telegram 主程序及更新器。默认 TCP+UDP，兼顾消息收发、媒体加载与语音通话。"
    },
    {
        L"discord",
        L"Discord", L"Discord 语音社区",
        L"Messaging", L"即时通讯",
        L"Discord.exe; Update.exe",
        L"*", L"*", L"BOTH",
        L"Covers Discord client and updater. TCP+UDP is required for voice channels and screen sharing.",
        L"包含 Discord 主程序及更新进程。默认 TCP+UDP，确保语音频道与屏幕共享正常走代理。"
    },
    {
        L"steam",
        L"Steam", L"Steam 游戏平台",
        L"Gaming", L"游戏平台",
        L"steam.exe; steamwebhelper.exe; steamservice.exe; gameoverlayui.exe",
        L"*", L"*", L"BOTH",
        L"Includes Steam client, store webhelper, service, and overlay. TCP+UDP covers store, downloads, and matchmaking.",
        L"包含 Steam 主程序、商店网页内核、后台服务与游戏内覆盖层。默认 TCP+UDP，覆盖商店、社区与联机。"
    },
    {
        L"battlenet",
        L"Battle.net / WoW", L"暴雪战网 / 魔兽世界",
        L"Gaming", L"游戏平台",
        L"Battle.net.exe; Agent.exe; Wow.exe; WowClassic.exe",
        L"*", L"*", L"BOTH",
        L"Covers Battle.net launcher, update agent, and World of Warcraft clients over TCP+UDP.",
        L"包含战网客户端、Agent 更新服务以及魔兽世界正式服/怀旧服主进程。默认 TCP+UDP。"
    },
    {
        L"epic",
        L"Epic Games", L"Epic Games 启动器",
        L"Gaming", L"游戏平台",
        L"EpicGamesLauncher.exe; EpicWebHelper.exe; EOSOverlayRenderer-Win64-Shipping.exe",
        L"*", L"*", L"BOTH",
        L"Covers Epic Games Launcher, embedded browser helper, and Epic Online Services overlay.",
        L"包含 Epic 启动器、内置网页进程与 EOS 联机覆盖层。默认 TCP+UDP。"
    },
    {
        L"git",
        L"Git & OpenSSH", L"Git 与 OpenSSH",
        L"Dev Tools", L"开发工具",
        L"git.exe; ssh.exe; git-remote-https.exe; git-remote-http.exe; scp.exe",
        L"*", L"*", L"TCP",
        L"Covers git CLI, HTTPS remote helpers, and SSH/SCP connections (GitHub/GitLab push & pull).",
        L"包含 git 命令行、HTTPS 远程拉取进程及 ssh/scp，解决 GitHub/GitLab 克隆与推送慢或超时问题。"
    },
    {
        L"vscode",
        L"Visual Studio Code", L"Visual Studio Code",
        L"Dev Tools", L"开发工具",
        L"Code.exe; rg.exe",
        L"*", L"*", L"TCP",
        L"Covers VS Code editor, extension marketplace, Copilot/AI plugins, and remote connections.",
        L"包含 VS Code 主程序与辅助进程，覆盖插件市场、AI 扩展及远程开发连接。默认 TCP。"
    },
    {
        L"cli_dev",
        L"Python / Node / CLI", L"Python / Node.js / 命令行工具",
        L"Dev Tools", L"开发工具",
        L"python.exe; pythonw.exe; pip.exe; node.exe; npm.exe; curl.exe; winget.exe",
        L"*", L"*", L"TCP",
        L"Covers common CLI runtimes and package managers (pip, npm, curl, winget).",
        L"包含 Python、pip、Node.js、npm、curl 与 winget 等常用命令行与包管理工具。默认 TCP。"
    },
    {
        L"docker",
        L"Docker Desktop", L"Docker Desktop 容器",
        L"Dev Tools", L"开发工具",
        L"Docker Desktop.exe; com.docker.backend.exe; docker.exe",
        L"*", L"*", L"TCP",
        L"Covers Docker Desktop UI, backend engine, and CLI for image pulls from Docker Hub.",
        L"包含 Docker Desktop 界面、后台引擎及 CLI，加速镜像拉取与仓库访问。默认 TCP。"
    },
    {
        L"spotify",
        L"Spotify", L"Spotify 音乐",
        L"Media", L"影音娱乐",
        L"Spotify.exe",
        L"*", L"*", L"TCP",
        L"Routes Spotify desktop client login and audio streaming over TCP.",
        L"代理 Spotify 桌面端登录、曲库加载与音频流。默认 TCP。"
    },
    {
        L"potplayer",
        L"PotPlayer", L"PotPlayer 播放器",
        L"Media", L"影音娱乐",
        L"PotPlayerMini64.exe; PotPlayerMini.exe; PotPlayer64.exe; PotPlayer.exe",
        L"*", L"*", L"TCP",
        L"Covers 64-bit and 32-bit PotPlayer builds for online streams and subtitle downloads.",
        L"包含 64 位与 32 位 PotPlayer 常见进程名，适用于在线流媒体播放与字幕检索。默认 TCP。"
    },
    {
        L"onedrive",
        L"OneDrive & MS Store", L"OneDrive 与微软商店",
        L"System", L"系统工具",
        L"OneDrive.exe; WinStore.App.exe",
        L"*", L"*", L"TCP",
        L"Covers OneDrive cloud sync and Microsoft Store downloads over TCP.",
        L"包含 OneDrive 云盘同步与微软应用商店下载进程。默认 TCP。"
    }
};

#define SIMPLE_PRESET_COUNT ((int)(sizeof(g_simplePresets) / sizeof(g_simplePresets[0])))

typedef struct {
    BOOL     checked[SIMPLE_PRESET_COUNT];
    BOOL     running[SIMPLE_PRESET_COUNT];
    int      shown[SIMPLE_PRESET_COUNT];
    int      shownN;
    BOOL     suppressCheck;
    wchar_t  customApps[PB_APPS_MAX];

    // Step 2 state (preserved when clicking Back)
    int      egressType;          // SimpleEgressType
    wchar_t  host[128];
    wchar_t  port[16];
    BOOL     sendDomain;
    BOOL     useAuth;
    wchar_t  user[128];
    wchar_t  pass[128];
    BOOL     replaceExisting;
} SimpleWizardState;

static const wchar_t* SimplePresetName(const SimpleAppPreset* p) { return g_lang ? p->nameZh : p->nameEn; }
static const wchar_t* SimplePresetCat(const SimpleAppPreset* p)  { return g_lang ? p->catZh  : p->catEn; }
static const wchar_t* SimplePresetDesc(const SimpleAppPreset* p) { return g_lang ? p->descZh : p->descEn; }

// Build the rule name written by Simple Mode for a given preset.
static void SimpleFormatRuleName(const SimpleAppPreset* p, wchar_t* out, size_t cch)
{
    _snwprintf_s(out, cch, _TRUNCATE, L"%s%s", SIMPLE_RULE_PREFIX, SimplePresetName(p));
}

// Effective protocol written for a preset given the chosen egress type.
// HTTP proxies do not carry UDP, so BOTH automatically narrows to TCP for HTTP.
static const wchar_t* SimpleEffectiveProto(const wchar_t* presetProto, int egressType)
{
    if (egressType == SM_EGRESS_HTTP && _wcsicmp(presetProto, L"BOTH") == 0) return L"TCP";
    return presetProto;
}

static BOOL SimpleIsSimpleRuleName(const wchar_t* name)
{
    return name && _wcsnicmp(name, SIMPLE_RULE_PREFIX, wcslen(SIMPLE_RULE_PREFIX)) == 0;
}

// Mark presets that currently have at least one matching process running.
static void SimpleDetectRunningPresets(SimpleWizardState* st)
{
    PPRow* rows = NULL;
    int n = g_ppEnumerate(&rows);
    for (int i = 0; i < SIMPLE_PRESET_COUNT; i++) st->running[i] = FALSE;
    if (n > 0 && rows)
    {
        for (int r = 0; r < n; r++)
        {
            for (int i = 0; i < SIMPLE_PRESET_COUNT; i++)
            {
                if (!st->running[i] && AppListContains(g_simplePresets[i].procs, rows[r].name))
                    st->running[i] = TRUE;
            }
        }
    }
    free(rows);
}

// Pre-check presets that match existing [Simple] rules in the active profile so re-opening
// Simple Mode lets the user adjust previous selections cleanly.
static void SimpleSeedFromProfile(SimpleWizardState* st)
{
    st->egressType = SM_EGRESS_SOCKS5;
    lstrcpynW(st->host, L"127.0.0.1", ARRAYSIZE(st->host));
    lstrcpynW(st->port, L"7890", ARRAYSIZE(st->port));
    st->sendDomain = TRUE;
    st->useAuth = FALSE;
    st->user[0] = 0;
    st->pass[0] = 0;
    st->replaceExisting = TRUE;

    // Seed proxy address/port/type from existing default proxy if present.
    UINT32 defId = EffectiveDefaultCfg();
    for (int i = 0; i < g_profile.cfgCount; i++)
    {
        const PBConfig* c = &g_profile.cfg[i];
        if ((defId ? (c->storedId == defId) : (i == 0)) && !PB_IS_CHAIN(c))
        {
            st->egressType = (_wcsicmp(c->type, L"HTTP") == 0) ? SM_EGRESS_HTTP : SM_EGRESS_SOCKS5;
            if (c->host[0]) lstrcpynW(st->host, c->host, ARRAYSIZE(st->host));
            if (c->port[0]) lstrcpynW(st->port, c->port, ARRAYSIZE(st->port));
            st->sendDomain = c->sendDomain ? TRUE : FALSE;
            if (c->user[0])
            {
                st->useAuth = TRUE;
                lstrcpynW(st->user, c->user, ARRAYSIZE(st->user));
                lstrcpynW(st->pass, c->pass, ARRAYSIZE(st->pass));
            }
            break;
        }
    }

    // Pre-check any presets that already exist as [Simple] rules.
    for (int r = 0; r < g_profile.ruleCount; r++)
    {
        const PBRule* rule = &g_profile.rule[r];
        if (!SimpleIsSimpleRuleName(rule->name)) continue;
        BOOL matchedPreset = FALSE;
        for (int i = 0; i < SIMPLE_PRESET_COUNT; i++)
        {
            if (_wcsicmp(rule->proc, g_simplePresets[i].procs) == 0)
            {
                st->checked[i] = TRUE;
                matchedPreset = TRUE;
                break;
            }
        }
        if (!matchedPreset && rule->proc[0] && wcscmp(rule->proc, L"*") != 0)
        {
            if (st->customApps[0])
            {
                size_t len = wcslen(st->customApps);
                _snwprintf_s(st->customApps + len, ARRAYSIZE(st->customApps) - len, _TRUNCATE, L"; %s", rule->proc);
            }
            else
            {
                lstrcpynW(st->customApps, rule->proc, ARRAYSIZE(st->customApps));
            }
        }
    }
}

static int SimpleCountCheckedPresets(const SimpleWizardState* st)
{
    int c = 0;
    for (int i = 0; i < SIMPLE_PRESET_COUNT; i++) if (st->checked[i]) c++;
    return c;
}

static BOOL SimpleHasCustomApps(const wchar_t* s)
{
    if (!s) return FALSE;
    while (*s) { if (*s > L' ' && *s != L';' && *s != L',') return TRUE; s++; }
    return FALSE;
}

static void SimpleUpdateStep1Detail(HWND dlg, const SimpleWizardState* st, int presetIdx)
{
    (void)st;
    if (presetIdx < 0 || presetIdx >= SIMPLE_PRESET_COUNT)
    {
        SetDlgItemTextW(dlg, IDC_SA_DETAIL, T(S_SM_DETAIL_HINT));
        return;
    }
    const SimpleAppPreset* p = &g_simplePresets[presetIdx];
    wchar_t buf[1024];
    _snwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE,
                 T(S_SM_DETAIL_FMT),
                 SimplePresetName(p),
                 SimplePresetCat(p),
                 p->procs,
                 p->proto,
                 p->hosts,
                 p->ports,
                 SimplePresetDesc(p));
    SetDlgItemTextW(dlg, IDC_SA_DETAIL, buf);
}

static void SimpleUpdateStep1Summary(HWND dlg, const SimpleWizardState* st)
{
    int presets = SimpleCountCheckedPresets(st);
    wchar_t custom[PB_APPS_MAX];
    GetDlgItemTextW(dlg, IDC_SA_CUSTOM, custom, ARRAYSIZE(custom));
    BOOL hasCustom = SimpleHasCustomApps(custom);
    wchar_t buf[256];
    _snwprintf_s(buf, ARRAYSIZE(buf), _TRUNCATE, T(S_SM_SELECTED_FMT), presets, hasCustom ? 1 : 0);
    SetDlgItemTextW(dlg, IDC_SA_SUMMARY, buf);
    EnableWindow(GetDlgItem(dlg, IDC_SA_NEXT), (presets > 0 || hasCustom) ? TRUE : FALSE);
}

static void SimpleRefillPresetList(HWND dlg, SimpleWizardState* st)
{
    HWND lv = GetDlgItem(dlg, IDC_SA_LIST);
    wchar_t q[128]; GetDlgItemTextW(dlg, IDC_SA_SEARCH, q, ARRAYSIZE(q));
    wchar_t words[6][48]; int nw = 0;
    for (const wchar_t* p = q; *p && nw < 6; )
    {
        while (*p && *p <= L' ') p++;
        if (!*p) break;
        int k = 0; while (*p && *p > L' ') { if (k < 47) words[nw][k++] = *p; p++; }
        words[nw++][k] = 0;
    }

    st->suppressCheck = TRUE;
    SendMessageW(lv, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(lv);
    st->shownN = 0;

    for (int i = 0; i < SIMPLE_PRESET_COUNT; i++)
    {
        const SimpleAppPreset* p = &g_simplePresets[i];
        BOOL ok = TRUE;
        for (int w = 0; w < nw && ok; w++)
        {
            ok = ContainsCI(p->nameEn, words[w]) || ContainsCI(p->nameZh, words[w]) ||
                 ContainsCI(p->catEn,  words[w]) || ContainsCI(p->catZh,  words[w]) ||
                 ContainsCI(p->procs,  words[w]);
        }
        if (!ok) continue;

        int row = st->shownN++;
        st->shown[row] = i;

        wchar_t label[160];
        if (st->running[i])
            _snwprintf_s(label, ARRAYSIZE(label), _TRUNCATE, L"%s %s", SimplePresetName(p), T(S_SM_RUNNING_TAG));
        else
            lstrcpynW(label, SimplePresetName(p), ARRAYSIZE(label));

        LVITEMW it; ZeroMemory(&it, sizeof(it));
        it.mask = LVIF_TEXT; it.iItem = row; it.pszText = label;
        ListView_InsertItem(lv, &it);
        ListView_SetItemText(lv, row, 1, (LPWSTR)SimplePresetCat(p));
        ListView_SetItemText(lv, row, 2, (LPWSTR)p->procs);

        wchar_t rulePreview[64];
        _snwprintf_s(rulePreview, ARRAYSIZE(rulePreview), _TRUNCATE, L"%s | %s:%s", p->proto, p->hosts, p->ports);
        ListView_SetItemText(lv, row, 3, rulePreview);
        ListView_SetCheckState(lv, row, st->checked[i]);
    }
    SendMessageW(lv, WM_SETREDRAW, TRUE, 0);
    st->suppressCheck = FALSE;

    if (st->shownN > 0)
    {
        ListView_SetItemState(lv, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        SimpleUpdateStep1Detail(dlg, st, st->shown[0]);
    }
    else
    {
        SimpleUpdateStep1Detail(dlg, st, -1);
    }
    SimpleUpdateStep1Summary(dlg, st);
}

// Append chosen executables into IDC_SA_CUSTOM without duplicates.
static void SimpleAppendCustomApps(HWND dlg, const AppList* l)
{
    HWND e = GetDlgItem(dlg, IDC_SA_CUSTOM);
    wchar_t out[PB_APPS_MAX];
    GetWindowTextW(e, out, ARRAYSIZE(out));
    int added = 0, bad = 0;
    for (int i = 0; i < l->n; i++)
    {
        const wchar_t* nm = l->v[i];
        size_t len = out[0] ? wcslen(out) : 0, nl = nm ? wcslen(nm) : 0;
        if (!nm || nl == 0 || wcspbrk(nm, L";,\"")) { bad++; continue; }
        if (AppListContains(out, nm)) continue;
        const wchar_t* sep = (len == 0) ? L"" : (out[len - 1] == L';') ? L" " : L"; ";
        if (len + wcslen(sep) + nl >= PB_APPS_MAX) { bad++; continue; }
        _snwprintf_s(out + len, PB_APPS_MAX - len, _TRUNCATE, L"%s%s", sep, nm);
        added++;
    }
    if (added) SetWindowTextW(e, out);
    if (bad > 0)
    {
        wchar_t m[256]; _snwprintf_s(m, ARRAYSIZE(m), _TRUNCATE, T(S_PP_FULL), PB_APPS_MAX - 1, bad);
        MessageBoxW(dlg, m, APP_TITLE, MB_OK | MB_ICONWARNING);
    }
}

// Step 1 Dialog: Select Programs (Recommended Presets + Custom/Running/Browse)
// Returns: 1 = Next, 0 = Cancel.
static INT_PTR CALLBACK SimpleAppsDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    SimpleWizardState* st = (SimpleWizardState*)GetWindowLongPtrW(dlg, GWLP_USERDATA);
    switch (msg)
    {
    case WM_INITDIALOG:
    {
        st = (SimpleWizardState*)lp;
        SetWindowLongPtrW(dlg, GWLP_USERDATA, (LONG_PTR)st);

        SetWindowTextW(dlg, T(S_SM_DLG1_TITLE));
        SetDlgItemTextW(dlg, IDC_SA_TITLE,    T(S_SM_STEP1_DESC));
        SetDlgItemTextW(dlg, IDC_SA_DETAIL_G, T(S_SM_DETAIL_GRP));
        SetDlgItemTextW(dlg, IDC_SA_CUSTOM_L, T(S_SM_CUSTOM_LBL));
        SetDlgItemTextW(dlg, IDC_SA_RUNNING,  T(S_BTN_RUNNING));
        SetDlgItemTextW(dlg, IDC_SA_BROWSE,   T(S_BTN_BROWSE));
        SetDlgItemTextW(dlg, IDC_SA_NEXT,     T(S_SM_BTN_NEXT));
        SetDlgItemTextW(dlg, IDCANCEL,        T(S_BTN_CANCEL));

        SendDlgItemMessageW(dlg, IDC_SA_SEARCH, EM_LIMITTEXT, 127, 0);
        SendDlgItemMessageW(dlg, IDC_SA_SEARCH, EM_SETCUEBANNER, TRUE, (LPARAM)T(S_SM_SEARCH_CUE));
        SendDlgItemMessageW(dlg, IDC_SA_CUSTOM, EM_LIMITTEXT, PB_APPS_MAX - 1, 0);
        SendDlgItemMessageW(dlg, IDC_SA_CUSTOM, EM_SETCUEBANNER, TRUE, (LPARAM)T(S_SM_CUSTOM_CUE));
        SetDlgItemTextW(dlg, IDC_SA_CUSTOM, st->customApps);

        InitDarkMode(dlg);
        HWND lv = GetDlgItem(dlg, IDC_SA_LIST);
        DarkListView(lv, LVS_EX_CHECKBOXES);
        struct { int s; int w; } cols[] = {
            { S_SM_COL_APP,   160 },
            { S_SM_COL_CAT,    75 },
            { S_SM_COL_PROCS, 260 },
            { S_SM_COL_RULE,  110 }
        };
        LVCOLUMNW c; c.mask = LVCF_TEXT | LVCF_WIDTH;
        for (int i = 0; i < 4; i++) { c.pszText = (LPWSTR)T(cols[i].s); c.cx = cols[i].w; ListView_InsertColumn(lv, i, &c); }
        FillColumns(lv, 4);

        SimpleRefillPresetList(dlg, st);
        return TRUE;
    }
    PB_DARK_CTLCOLORS;
    case WM_NOTIFY:
    {
        LPNMHDR nh = (LPNMHDR)lp;
        if (nh->idFrom == IDC_SA_LIST && st)
        {
            if (nh->code == LVN_ITEMCHANGED)
            {
                LPNMLISTVIEW lv = (LPNMLISTVIEW)lp;
                if (lv->iItem >= 0 && lv->iItem < st->shownN)
                {
                    int pidx = st->shown[lv->iItem];
                    if ((lv->uChanged & LVIF_STATE) && (lv->uNewState & LVIS_SELECTED))
                        SimpleUpdateStep1Detail(dlg, st, pidx);
                    if (!st->suppressCheck && (lv->uChanged & LVIF_STATE) &&
                        ((lv->uNewState ^ lv->uOldState) & LVIS_STATEIMAGEMASK))
                    {
                        st->checked[pidx] = ListView_GetCheckState(nh->hwndFrom, lv->iItem) ? TRUE : FALSE;
                        SimpleUpdateStep1Summary(dlg, st);
                    }
                }
            }
            else if (nh->code == NM_DBLCLK)
            {
                int row = ListView_GetNextItem(nh->hwndFrom, -1, LVNI_SELECTED);
                if (row >= 0 && row < st->shownN)
                {
                    BOOL now = !ListView_GetCheckState(nh->hwndFrom, row);
                    ListView_SetCheckState(nh->hwndFrom, row, now);
                }
            }
        }
        return TRUE;
    }
    case WM_COMMAND:
        switch (LOWORD(wp))
        {
        case IDC_SA_SEARCH:
            if (HIWORD(wp) == EN_CHANGE && st) SimpleRefillPresetList(dlg, st);
            return TRUE;
        case IDC_SA_CLEAR:
            SetDlgItemTextW(dlg, IDC_SA_SEARCH, L"");
            return TRUE;
        case IDC_SA_CUSTOM:
            if (HIWORD(wp) == EN_CHANGE && st) SimpleUpdateStep1Summary(dlg, st);
            return TRUE;
        case IDC_SA_RUNNING:
        {
            AppList l = { 0 };
            if (DialogBoxParamW(g_hInst, MAKEINTRESOURCEW(IDD_PROCPICK), dlg, ProcPickDlgProc, (LPARAM)&l) == 1)
            {
                SimpleAppendCustomApps(dlg, &l);
                if (st) SimpleUpdateStep1Summary(dlg, st);
            }
            AppListFree(&l);
            return TRUE;
        }
        case IDC_SA_BROWSE:
        {
            AppList l = { 0 };
            if (BrowseExecutables(dlg, &l))
            {
                SimpleAppendCustomApps(dlg, &l);
                if (st) SimpleUpdateStep1Summary(dlg, st);
            }
            AppListFree(&l);
            return TRUE;
        }
        case IDC_SA_NEXT:
        case IDOK:
        {
            if (!st) return TRUE;
            GetDlgItemTextW(dlg, IDC_SA_CUSTOM, st->customApps, ARRAYSIZE(st->customApps));
            if (SimpleCountCheckedPresets(st) == 0 && !SimpleHasCustomApps(st->customApps))
            {
                MessageBoxW(dlg, T(S_SM_ERR_NOAPP), APP_TITLE, MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            EndDialog(dlg, 1);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(dlg, 0);
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// Sync Step 2 control enablement and helper text based on selected Egress Type & Auth checkbox.
static void SimpleSyncStep2Controls(HWND dlg, const SimpleWizardState* st)
{
    int et = (int)SendMessageW(GetDlgItem(dlg, IDC_SP_TYPE), CB_GETCURSEL, 0, 0);
    if (et < 0) et = SM_EGRESS_SOCKS5;
    BOOL needsProxy = (et == SM_EGRESS_SOCKS5 || et == SM_EGRESS_HTTP);
    BOOL authOn = needsProxy && (IsDlgButtonChecked(dlg, IDC_SP_AUTH) == BST_CHECKED);

    EnableWindow(GetDlgItem(dlg, IDC_SP_ADDR),       needsProxy);
    EnableWindow(GetDlgItem(dlg, IDC_SP_PORT),       needsProxy);
    EnableWindow(GetDlgItem(dlg, IDC_SP_SENDDOMAIN), needsProxy);
    EnableWindow(GetDlgItem(dlg, IDC_SP_AUTH),       needsProxy);
    EnableWindow(GetDlgItem(dlg, IDC_SP_USER),       authOn);
    EnableWindow(GetDlgItem(dlg, IDC_SP_PASS),       authOn);
    EnableWindow(GetDlgItem(dlg, IDC_SP_TEST),       needsProxy);

    int ruleCount = SimpleCountCheckedPresets(st) + (SimpleHasCustomApps(st->customApps) ? 1 : 0);
    wchar_t note[320];
    if (et == SM_EGRESS_HTTP)
        _snwprintf_s(note, ARRAYSIZE(note), _TRUNCATE, T(S_SM_NOTE_HTTP), ruleCount);
    else if (et == SM_EGRESS_DIRECT)
        _snwprintf_s(note, ARRAYSIZE(note), _TRUNCATE, T(S_SM_NOTE_DIRECT), ruleCount);
    else if (et == SM_EGRESS_BLOCK)
        _snwprintf_s(note, ARRAYSIZE(note), _TRUNCATE, T(S_SM_NOTE_BLOCK), ruleCount);
    else
        _snwprintf_s(note, ARRAYSIZE(note), _TRUNCATE, T(S_SM_NOTE_SOCKS5), ruleCount);
    SetDlgItemTextW(dlg, IDC_SP_NOTE, note);
}

static void SimpleReadStep2ToState(HWND dlg, SimpleWizardState* st)
{
    int et = (int)SendMessageW(GetDlgItem(dlg, IDC_SP_TYPE), CB_GETCURSEL, 0, 0);
    st->egressType = (et >= 0 && et <= SM_EGRESS_BLOCK) ? et : SM_EGRESS_SOCKS5;
    GetDlgItemTextW(dlg, IDC_SP_ADDR, st->host, ARRAYSIZE(st->host));
    GetDlgItemTextW(dlg, IDC_SP_PORT, st->port, ARRAYSIZE(st->port));
    st->sendDomain = (IsDlgButtonChecked(dlg, IDC_SP_SENDDOMAIN) == BST_CHECKED) ? TRUE : FALSE;
    st->useAuth    = (IsDlgButtonChecked(dlg, IDC_SP_AUTH) == BST_CHECKED) ? TRUE : FALSE;
    GetDlgItemTextW(dlg, IDC_SP_USER, st->user, ARRAYSIZE(st->user));
    GetDlgItemTextW(dlg, IDC_SP_PASS, st->pass, ARRAYSIZE(st->pass));
    st->replaceExisting = (IsDlgButtonChecked(dlg, IDC_SP_REPLACE) == BST_CHECKED) ? TRUE : FALSE;
}

// Find an existing matching non-chain PBConfig, or create and register a new one.
// Returns storedId (0 on failure).
static UINT32 SimpleEnsureProxyConfig(const SimpleWizardState* st)
{
    const wchar_t* typeStr = (st->egressType == SM_EGRESS_HTTP) ? L"HTTP" : L"SOCKS5";
    const wchar_t* userStr = st->useAuth ? st->user : L"";
    const wchar_t* passStr = st->useAuth ? st->pass : L"";
    int sd = st->sendDomain ? 1 : 0;

    for (int i = 0; i < g_profile.cfgCount; i++)
    {
        const PBConfig* c = &g_profile.cfg[i];
        if (PB_IS_CHAIN(c)) continue;
        if (_wcsicmp(c->type, typeStr) == 0 &&
            _wcsicmp(c->host, st->host) == 0 &&
            _wcsicmp(c->port, st->port) == 0 &&
            wcscmp(c->user, userStr) == 0 &&
            wcscmp(c->pass, passStr) == 0 &&
            c->sendDomain == sd)
        {
            return c->storedId;
        }
    }

    if (g_profile.cfgCount >= PB_MAX_CFG) return 0;
    PBConfig c; ZeroMemory(&c, sizeof(c));
    _snwprintf_s(c.name, ARRAYSIZE(c.name), _TRUNCATE, L"%s (%s:%s)", typeStr, st->host, st->port);
    lstrcpynW(c.type, typeStr, ARRAYSIZE(c.type));
    lstrcpynW(c.host, st->host, ARRAYSIZE(c.host));
    lstrcpynW(c.port, st->port, ARRAYSIZE(c.port));
    lstrcpynW(c.user, userStr, ARRAYSIZE(c.user));
    lstrcpynW(c.pass, passStr, ARRAYSIZE(c.pass));
    c.sendDomain = sd;

    UINT32 nid = EngineAddCfg(&c);
    if (nid == 0) return 0;
    c.nativeId = nid;
    c.storedId = PB_AllocConfigId(&g_profile);
    g_profile.cfg[g_profile.cfgCount++] = c;
    if (g_profile.defaultCfgId == 0) g_profile.defaultCfgId = c.storedId;
    ResyncDefaultRules();
    return c.storedId;
}

// Auto-write all rules from the Simple Mode wizard into g_profile + live engine.
// Returns number of rules written, or -1 on error.
static int SimpleModeApply(const SimpleWizardState* st)
{
    UINT32 cfgStoredId = 0;
    const wchar_t* actionStr = L"PROXY";
    if (st->egressType == SM_EGRESS_DIRECT)
    {
        actionStr = L"DIRECT";
    }
    else if (st->egressType == SM_EGRESS_BLOCK)
    {
        actionStr = L"BLOCK";
    }
    else
    {
        cfgStoredId = SimpleEnsureProxyConfig(st);
        if (cfgStoredId == 0) return -1;
    }

    // Remove previous Simple Mode rules when replaceExisting is enabled.
    if (st->replaceExisting)
    {
        for (int i = g_profile.ruleCount - 1; i >= 0; i--)
        {
            if (SimpleIsSimpleRuleName(g_profile.rule[i].name))
            {
                if (g_profile.rule[i].nativeId && g_api.DeleteRule)
                    g_api.DeleteRule(g_profile.rule[i].nativeId);
                for (int j = i; j < g_profile.ruleCount - 1; j++)
                    g_profile.rule[j] = g_profile.rule[j + 1];
                g_profile.ruleCount--;
            }
        }
    }

    int written = 0;
    for (int i = 0; i < SIMPLE_PRESET_COUNT; i++)
    {
        if (!st->checked[i]) continue;
        if (g_profile.ruleCount >= PB_MAX_RULE) break;

        const SimpleAppPreset* p = &g_simplePresets[i];
        PBRule r; ZeroMemory(&r, sizeof(r));
        SimpleFormatRuleName(p, r.name, ARRAYSIZE(r.name));
        lstrcpynW(r.proc,   p->procs, ARRAYSIZE(r.proc));
        lstrcpynW(r.hosts,  p->hosts, ARRAYSIZE(r.hosts));
        lstrcpynW(r.ports,  p->ports, ARRAYSIZE(r.ports));
        lstrcpynW(r.proto,  SimpleEffectiveProto(p->proto, st->egressType), ARRAYSIZE(r.proto));
        lstrcpynW(r.action, actionStr, ARRAYSIZE(r.action));
        r.enabled     = 1;
        r.localhost   = 0;
        r.cfgStoredId = cfgStoredId;

        r.nativeId = EngineAddRule(&r);
        g_profile.rule[g_profile.ruleCount++] = r;
        written++;
    }

    if (SimpleHasCustomApps(st->customApps) && g_profile.ruleCount < PB_MAX_RULE)
    {
        PBRule r; ZeroMemory(&r, sizeof(r));
        _snwprintf_s(r.name, ARRAYSIZE(r.name), _TRUNCATE, L"%s%s", SIMPLE_RULE_PREFIX, T(S_SM_CUSTOM_RULENAME));
        lstrcpynW(r.proc, st->customApps, ARRAYSIZE(r.proc));
        PB_ListNormalize(r.proc);
        lstrcpynW(r.hosts,  L"*", ARRAYSIZE(r.hosts));
        lstrcpynW(r.ports,  L"*", ARRAYSIZE(r.ports));
        lstrcpynW(r.proto,  (st->egressType == SM_EGRESS_HTTP) ? L"TCP" : L"BOTH", ARRAYSIZE(r.proto));
        lstrcpynW(r.action, actionStr, ARRAYSIZE(r.action));
        r.enabled     = 1;
        r.localhost   = 0;
        r.cfgStoredId = cfgStoredId;

        r.nativeId = EngineAddRule(&r);
        g_profile.rule[g_profile.ruleCount++] = r;
        written++;
    }

    // Ensure ProxyBridge is enabled and persist profile.
    if (!g_proxyEnabled)
    {
        g_proxyEnabled = TRUE;
        if (g_api.SetEnabled) g_api.SetEnabled(TRUE);
    }
    SaveActive();
    if (g_hMain)
    {
        UpdateTitle();
        TrayUpdateTip();
        SyncMenuChecks(g_hMain);
    }

    // Log a clear summary in Activity Log.
    wchar_t logMsg[256];
    if (st->egressType == SM_EGRESS_DIRECT || st->egressType == SM_EGRESS_BLOCK)
        _snwprintf_s(logMsg, ARRAYSIZE(logMsg), _TRUNCATE, T(S_SM_LOG_APPLIED_ACT), written, actionStr);
    else
        _snwprintf_s(logMsg, ARRAYSIZE(logMsg), _TRUNCATE, T(S_SM_LOG_APPLIED),
                     written, (st->egressType == SM_EGRESS_HTTP) ? L"HTTP" : L"SOCKS5", st->host, st->port);
    LogStoreAdd(&g_actStore, logMsg);
    return written;
}

// Step 2 Dialog: Proxy Address, Port & Egress Type
// Returns: 1 = Applied, 2 = Back to Step 1, 0 = Cancel.
static INT_PTR CALLBACK SimpleProxyDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    SimpleWizardState* st = (SimpleWizardState*)GetWindowLongPtrW(dlg, GWLP_USERDATA);
    switch (msg)
    {
    case WM_INITDIALOG:
    {
        st = (SimpleWizardState*)lp;
        SetWindowLongPtrW(dlg, GWLP_USERDATA, (LONG_PTR)st);

        SetWindowTextW(dlg, T(S_SM_DLG2_TITLE));
        int presets = SimpleCountCheckedPresets(st);
        BOOL hasCustom = SimpleHasCustomApps(st->customApps);
        wchar_t hdr[256];
        _snwprintf_s(hdr, ARRAYSIZE(hdr), _TRUNCATE, T(S_SM_STEP2_DESC), presets, hasCustom ? 1 : 0);
        SetDlgItemTextW(dlg, IDC_SP_TITLE,      hdr);
        SetDlgItemTextW(dlg, IDC_SP_G_PROXY,    T(S_SM_GRP_PROXY));
        SetDlgItemTextW(dlg, IDC_SP_L_TYPE,     T(S_SM_L_EGRESS));
        SetDlgItemTextW(dlg, IDC_SP_L_ADDR,     T(S_L_ADDR));
        SetDlgItemTextW(dlg, IDC_SP_L_PORT,     T(S_L_PORT));
        SetDlgItemTextW(dlg, IDC_SP_SENDDOMAIN, T(S_CHK_SENDDOMAIN));
        SetDlgItemTextW(dlg, IDC_SP_G_AUTH,     T(S_G_AUTH));
        SetDlgItemTextW(dlg, IDC_SP_AUTH,       T(S_CHK_ENABLE));
        SetDlgItemTextW(dlg, IDC_SP_L_USER,     T(S_L_USER));
        SetDlgItemTextW(dlg, IDC_SP_L_PASS,     T(S_L_PASS));
        SetDlgItemTextW(dlg, IDC_SP_REPLACE,    T(S_SM_CHK_REPLACE));
        SetDlgItemTextW(dlg, IDC_SP_BACK,       T(S_SM_BTN_BACK));
        SetDlgItemTextW(dlg, IDC_SP_TEST,       T(S_BTN_CHECK));
        SetDlgItemTextW(dlg, IDC_SP_APPLY,      T(S_SM_BTN_APPLY));
        SetDlgItemTextW(dlg, IDCANCEL,          T(S_BTN_CANCEL));

        HWND cb = GetDlgItem(dlg, IDC_SP_TYPE);
        SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(S_SM_EGRESS_SOCKS5));
        SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(S_SM_EGRESS_HTTP));
        SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(S_SM_EGRESS_DIRECT));
        SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(S_SM_EGRESS_BLOCK));
        SendMessageW(cb, CB_SETCURSEL, st->egressType, 0);

        SetDlgItemTextW(dlg, IDC_SP_ADDR, st->host);
        SetDlgItemTextW(dlg, IDC_SP_PORT, st->port);
        CheckDlgButton(dlg, IDC_SP_SENDDOMAIN, st->sendDomain ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(dlg, IDC_SP_AUTH,       st->useAuth    ? BST_CHECKED : BST_UNCHECKED);
        SetDlgItemTextW(dlg, IDC_SP_USER, st->user);
        SetDlgItemTextW(dlg, IDC_SP_PASS, st->pass);
        CheckDlgButton(dlg, IDC_SP_REPLACE,    st->replaceExisting ? BST_CHECKED : BST_UNCHECKED);

        InitDarkMode(dlg);
        SimpleSyncStep2Controls(dlg, st);
        return TRUE;
    }
    PB_DARK_CTLCOLORS;
    case WM_COMMAND:
        switch (LOWORD(wp))
        {
        case IDC_SP_TYPE:
            if (HIWORD(wp) == CBN_SELCHANGE && st) SimpleSyncStep2Controls(dlg, st);
            return TRUE;
        case IDC_SP_AUTH:
            if (st) SimpleSyncStep2Controls(dlg, st);
            return TRUE;
        case IDC_SP_BACK:
            if (st) SimpleReadStep2ToState(dlg, st);
            EndDialog(dlg, 2);
            return TRUE;
        case IDC_SP_TEST:
        {
            if (!st) return TRUE;
            SimpleReadStep2ToState(dlg, st);
            if (!st->host[0]) { MessageBoxW(dlg, T(S_ERR_HOST), APP_TITLE, MB_OK | MB_ICONWARNING); return TRUE; }
            int portNum = _wtoi(st->port);
            if (portNum <= 0 || portNum > 65535) { MessageBoxW(dlg, T(S_SM_ERR_PORT), APP_TITLE, MB_OK | MB_ICONWARNING); return TRUE; }
            PBConfig tmp; ZeroMemory(&tmp, sizeof(tmp));
            lstrcpynW(tmp.type, (st->egressType == SM_EGRESS_HTTP) ? L"HTTP" : L"SOCKS5", ARRAYSIZE(tmp.type));
            lstrcpynW(tmp.host, st->host, ARRAYSIZE(tmp.host));
            lstrcpynW(tmp.port, st->port, ARRAYSIZE(tmp.port));
            if (st->useAuth) { lstrcpynW(tmp.user, st->user, ARRAYSIZE(tmp.user)); lstrcpynW(tmp.pass, st->pass, ARRAYSIZE(tmp.pass)); }
            tmp.sendDomain = st->sendDomain ? 1 : 0;
            UINT32 tmpId = EngineAddCfg(&tmp);
            if (tmpId == 0) { MessageBoxW(dlg, T(S_ERR_ADDCFG), APP_TITLE, MB_OK | MB_ICONERROR); return TRUE; }
            DialogBoxParamW(g_hInst, MAKEINTRESOURCEW(IDD_CHECKER), dlg, CheckerDlgProc, (LPARAM)(UINT_PTR)tmpId);
            if (g_api.DeleteProxyConfig) g_api.DeleteProxyConfig(tmpId);
            return TRUE;
        }
        case IDC_SP_APPLY:
        case IDOK:
        {
            if (!st) return TRUE;
            SimpleReadStep2ToState(dlg, st);
            if (st->egressType == SM_EGRESS_SOCKS5 || st->egressType == SM_EGRESS_HTTP)
            {
                if (!st->host[0]) { MessageBoxW(dlg, T(S_ERR_HOST), APP_TITLE, MB_OK | MB_ICONWARNING); return TRUE; }
                int portNum = _wtoi(st->port);
                if (portNum <= 0 || portNum > 65535) { MessageBoxW(dlg, T(S_SM_ERR_PORT), APP_TITLE, MB_OK | MB_ICONWARNING); return TRUE; }
            }
            int written = SimpleModeApply(st);
            if (written < 0)
            {
                MessageBoxW(dlg, T(S_ERR_ADDCFG), APP_TITLE, MB_OK | MB_ICONERROR);
                return TRUE;
            }
            wchar_t done[256];
            _snwprintf_s(done, ARRAYSIZE(done), _TRUNCATE, T(S_SM_DONE_MSG), written);
            MessageBoxW(dlg, done, T(S_SM_DLG2_TITLE), MB_OK | MB_ICONINFORMATION);
            EndDialog(dlg, 1);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(dlg, 0);
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// Launch the 2-window Simple Mode wizard.
static void RunSimpleModeWizard(HWND owner)
{
    SimpleWizardState* st = (SimpleWizardState*)calloc(1, sizeof(SimpleWizardState));
    if (!st) return;
    SimpleDetectRunningPresets(st);
    SimpleSeedFromProfile(st);

    for (;;)
    {
        INT_PTR r1 = DialogBoxParamW(g_hInst, MAKEINTRESOURCEW(IDD_SIMPLE_APPS), owner, SimpleAppsDlgProc, (LPARAM)st);
        if (r1 != 1) break;   // cancelled

        INT_PTR r2 = DialogBoxParamW(g_hInst, MAKEINTRESOURCEW(IDD_SIMPLE_PROXY), owner, SimpleProxyDlgProc, (LPARAM)st);
        if (r2 == 2) continue; // Back -> return to Step 1 with state preserved
        break;                 // Applied (1) or Cancelled (0)
    }
    free(st);
}

#endif // PB_UI_SIMPLE_MODE_H
