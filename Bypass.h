#pragma once

#include <cstdint>
#include <mutex>
#include <deque>
#include <vector>
#include <set>
#include <string>
#include <android/log.h>
#include <Il2Cpp.h>

// ─────────────────────────────────────────────────────────────────
//  ANTI-REPORT BYPASS
// ─────────────────────────────────────────────────────────────────

// Blocked message IDs
static const std::vector<uint32_t> BLOCKED_MSG_IDS = {
    431,453,1026,1079,1364,642,254,351,352,812,939,
    737,284,455,456,1047,1049,1051,1052,572,2067
};

static std::set<uint32_t> g_blockedMsgIDs = {
    431,453,1026,1079,1364,642,812,939,254,351,352,737,
    455,456,1047,1049,1051,1052,572,2067
};

static std::set<uint8_t> g_blockedCmds = {
    29,  // FFANTI - Main anti-cheat
    34,  // CREDITSCORE - Penalty/report system
    35,  // GAMESERVERMANAGER - Server validation
    38,  // CUSTOMEVENT - Anti-cheat events
    40,  // GIN - GGP anti-cheat
    42,  // CSRANKINGMATCH - Ranked validation
    43,  // BRRANKINGMATCH - Ranked validation
    50,  // REMATCH - Rematch punishment sync
    51,  // Garena
};

// ─────────────────────────────────────────────────────────────────
//  HOOK DECLARATIONS
// ─────────────────────────────────────────────────────────────────

// MatchGameClient::Send
static bool (*orig_MatchGameClient_Send)(void* self, uint32_t messageID, void* msg, uint8_t sendOption, bool cacheMsgAnyWay) = nullptr;
static bool hook_MatchGameClient_Send(void* instance, uint32_t messageID, void* msg, uint8_t sendOption, bool cacheMsgAnyWay) {
    if (g_blockedMsgIDs.find(messageID) != g_blockedMsgIDs.end()) {
        return false;
    }
    if (orig_MatchGameClient_Send) {
        return orig_MatchGameClient_Send(instance, messageID, msg, sendOption, cacheMsgAnyWay);
    }
    return false;
}

// NetworkDetectionClient::Send
static bool (*orig_NetworkDetectionClient_Send)(void* self, uint32_t messageID, void* msg, uint8_t sendOption, bool cacheMsgAnyWay) = nullptr;
static bool hook_NetworkDetectionClient_Send(void* self, uint32_t messageID, void* msg, uint8_t sendOption, bool cacheMsgAnyWay) {
    if (g_blockedMsgIDs.find(messageID) != g_blockedMsgIDs.end()) {
        return false;
    }
    if (orig_NetworkDetectionClient_Send) {
        return orig_NetworkDetectionClient_Send(self, messageID, msg, sendOption, cacheMsgAnyWay);
    }
    return false;
}

// ServiceClient2::Send
static bool (*orig_ServiceClient2_Send)(void* self, uint8_t cmd, void* data, int32_t byteCount, uint8_t region) = nullptr;
static bool hook_ServiceClient2_Send(void* self, uint8_t cmd, void* data, int32_t byteCount, uint8_t region) {
    if (g_blockedCmds.find(cmd) != g_blockedCmds.end()) {
        return true;
    }
    if (orig_ServiceClient2_Send) {
        return orig_ServiceClient2_Send(self, cmd, data, byteCount, region);
    }
    return false;
}

// OnSplittedDatagram
typedef void* (*OnSplittedDatagram_t)(void *instance, void *splittedMsg, void **bigMsg);
static OnSplittedDatagram_t orig_MatchGameClient_OnSplittedDatagram = nullptr;
static OnSplittedDatagram_t orig_MobileMatchGameClient_OnSplittedDatagram = nullptr;

static void* hook_OnSplittedDatagram(void *instance, void *splittedMsg, void **bigMsg) {
    if (splittedMsg) {
        uint32_t cmd = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(splittedMsg) + 0x18);
        if (g_blockedMsgIDs.find(cmd) != g_blockedMsgIDs.end()) {
            if (bigMsg) *bigMsg = nullptr;
            return nullptr;
        }
    }
    if (orig_MatchGameClient_OnSplittedDatagram) {
        return orig_MatchGameClient_OnSplittedDatagram(instance, splittedMsg, bigMsg);
    } else if (orig_MobileMatchGameClient_OnSplittedDatagram) {
        return orig_MobileMatchGameClient_OnSplittedDatagram(instance, splittedMsg, bigMsg);
    }
    return nullptr;
}

// SendMessageToLobby
typedef bool (*SendMessageToLobby_t)(void* thiz, int cmdType, uint32_t subCmdType, void* message, uint8_t regionID, bool ignoreDisconnectWnd);
static SendMessageToLobby_t orig_SendMessageToLobby = nullptr;

enum Proto : int {
    INIT        = 1,
    HEARTBEAT   = 2,
    MATCHMAKING = 3,
    ROOM        = 14,
    RECONNECTION = 17,
    HEARTBEATRANDOMMIN = 151,
    HEARTBEATRANDOMMAX = 255
};

static bool hook_SendMessageToLobby(void* thiz, int cmdType, uint32_t subCmdType, void* message, uint8_t regionID, bool ignoreDisconnectWnd) {
    if (g_blockedCmds.find(cmdType) != g_blockedCmds.end()) {
        return true;
    }
    if (cmdType == INIT || cmdType == HEARTBEAT || cmdType == RECONNECTION ||
        (cmdType >= HEARTBEATRANDOMMIN && cmdType <= HEARTBEATRANDOMMAX) ||
        cmdType == ROOM || cmdType == MATCHMAKING) {
        if (orig_SendMessageToLobby) {
            return orig_SendMessageToLobby(thiz, cmdType, subCmdType, message, regionID, ignoreDisconnectWnd);
        }
    }
    return true;
}

// UDPSession::Send
static void (*old_UDPSession_Send)(void* instance, uint32_t cmd, void* data, int32_t byteCount, uint8_t sendOption) = nullptr;
static void hook_UDPSession_Send(void* instance, uint32_t cmd, void* data, int32_t byteCount, uint8_t sendOption) {
    if (g_blockedMsgIDs.find(cmd) != g_blockedMsgIDs.end()) {
        return;
    }
    if (old_UDPSession_Send) {
        old_UDPSession_Send(instance, cmd, data, byteCount, sendOption);
    }
}

// ffantihack bypass
static bool (*orig_GetffantihackEnabled)(void *instance) = nullptr;
static bool hook_GetffantihackEnabled(void *instance) {
    return false;
}

static void (*orig_ProcessffantihackGGP)(void *instance, void *loginRes) = nullptr;
static void hook_ProcessffantihackGGP(void *instance, void *loginRes) {
    return;
}

static bool (*orig_GetffantihackEnabledTempValue)(void* _this, void* mtpSwitchDesc) = nullptr;
static bool hook_GetffantihackEnabledTempValue(void* _this, void* mtpSwitchDesc) {
    if (mtpSwitchDesc) {
        *(void**)((uintptr_t)mtpSwitchDesc + 0x10) = U3DStr("IND");
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x18) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x19) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1a) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1b) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1c) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1d) = false;
    }
    return false;
}

static void (*orig_ProcessffantihackOpen)(void* _this, void* mtpSwitchDesc) = nullptr;
static void hook_ProcessffantihackOpen(void* _this, void* mtpSwitchDesc) {
    if (mtpSwitchDesc) {
        *(void**)((uintptr_t)mtpSwitchDesc + 0x10) = U3DStr("IND");
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x18) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x19) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1a) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1b) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1c) = false;
        *(bool*)((uintptr_t)mtpSwitchDesc + 0x1d) = false;
    }
    if (orig_ProcessffantihackOpen) {
        orig_ProcessffantihackOpen(_this, mtpSwitchDesc);
    }
}

// Log blocking
static void (*orig_SendGameLagLog)(void*) = nullptr;
static void (*orig_SendGameMemoryLog)(void*) = nullptr;
static void (*orig_StartLogGameLag)(void*) = nullptr;
static void (*orig_LogReportCheat)(void*, uint64_t, uint32_t, void*, uint32_t*, bool, uint32_t, int32_t, monoString*, int32_t) = nullptr;
static void (*orig_LogReportCheatInHistory)(void*, uint64_t, uint32_t, void*, uint64_t, uint32_t*, uint32_t, monoString*) = nullptr;
static void (*orig_LogBRMatchResult)(void*, uint32_t, uint32_t, int32_t, uint32_t, uint32_t, int32_t) = nullptr;
static void (*orig_SendUGCOfflineMatchStats)(void*, void*, void*, void*) = nullptr;
static void (*orig_SendRematchFinishLog)(void*) = nullptr;

static void hook_SendGameLagLog(void* _this) { return; }
static void hook_SendGameMemoryLog(void* _this) { return; }
static void hook_StartLogGameLag(void* _this) { return; }
static void hook_LogReportCheat(void* _this, uint64_t a, uint32_t b, void* c, uint32_t* d, bool e, uint32_t f, int32_t g, monoString* h, int32_t i) { return; }
static void hook_LogReportCheatInHistory(void* _this, uint64_t a, uint32_t b, void* c, uint64_t d, uint32_t* e, uint32_t f, monoString* g) { return; }
static void hook_LogBRMatchResult(void* _this, uint32_t a, uint32_t b, int32_t c, uint32_t d, uint32_t e, int32_t f) { return; }
static void hook_SendUGCOfflineMatchStats(void* _this, void* a, void* b, void* c) { return; }
static void hook_SendRematchFinishLog(void* _this) { return; }

// ─────────────────────────────────────────────────────────────────
//  INIT FUNCTION
// ─────────────────────────────────────────────────────────────────
static void InitBypassHooks()
{
    // MatchGameClient::Send — namespace COW.GamePlay, 4 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW.GamePlay"), OBFUSCATE("MatchGameClient"),
            OBFUSCATE("Send"), 4),
        (void*)hook_MatchGameClient_Send,
        (void**)&orig_MatchGameClient_Send
    );

    // NetworkDetectionClient::Send — namespace COW.Net, 4 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW.Net"), OBFUSCATE("NetworkDetectionClient"),
            OBFUSCATE("Send"), 4),
        (void*)hook_NetworkDetectionClient_Send,
        (void**)&orig_NetworkDetectionClient_Send
    );

    // ServiceClient2::Send — namespace GCommon, 4 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("GCommon"), OBFUSCATE("ServiceClient2"),
            OBFUSCATE("Send"), 4),
        (void*)hook_ServiceClient2_Send,
        (void**)&orig_ServiceClient2_Send
    );

    // OnSplittedDatagram (MatchGameClient) — 2 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW.GamePlay"), OBFUSCATE("MatchGameClient"),
            OBFUSCATE("OnSplittedDatagram"), 2),
        (void*)hook_OnSplittedDatagram,
        (void**)&orig_MatchGameClient_OnSplittedDatagram
    );

    // SendMessageToLobby — UPDATED: class LobbyManager → ServiceConnectionManager, 5 params ✓
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW"), OBFUSCATE("ServiceConnectionManager"),
            OBFUSCATE("SendMessageToLobby"), 5),
        (void*)hook_SendMessageToLobby,
        (void**)&orig_SendMessageToLobby
    );

    // ffantihack bypass — UPDATED: param count 0 → 1 (dump: DHEHFAGCCDM(ReportGGPInfo))
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("ffantihack"), OBFUSCATE("MHJKABKLFEB"),
            OBFUSCATE("DHEHFAGCCDM"), 1),
        (void*)hook_GetffantihackEnabled,
        (void**)&orig_GetffantihackEnabled
    );

    // ProcessffantihackGGP — 1 param ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW"), OBFUSCATE("UIModelLogin"),
            OBFUSCATE("ProcessffantihackGGP"), 1),
        (void*)hook_ProcessffantihackGGP,
        (void**)&orig_ProcessffantihackGGP
    );

    // SendGameLagLog — 0 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW"), OBFUSCATE("EventLogger"),
            OBFUSCATE("SendGameLagLog"), 0),
        (void*)hook_SendGameLagLog,
        (void**)&orig_SendGameLagLog
    );

    // LogReportCheat — UPDATED: param count 9 → 10
    // dump: (UInt64, UInt32, BEADLMGGGGL, UInt32[], Boolean, UInt32, Int32, String, UInt32, EReportMethod)
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW"), OBFUSCATE("EventLogger"),
            OBFUSCATE("LogReportCheat"), 10),
        (void*)hook_LogReportCheat,
        (void**)&orig_LogReportCheat
    );

    // LogBRMatchResult — 6 params ✓ no change
    DobbyHook(
        (void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"),
            OBFUSCATE("COW"), OBFUSCATE("EventLogger"),
            OBFUSCATE("LogBRMatchResult"), 6),
        (void*)hook_LogBRMatchResult,
        (void**)&orig_LogBRMatchResult
    );

    LOGD("[fuckit] Anti-report hooks initialized");
}
