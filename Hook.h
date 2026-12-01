#pragma once
#include <stdio.h>
#include <string>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <Il2Cpp.h>
#include <Tools.h>
#include <Vector3.hpp>
#include <Color.h>
#include <Struct/main.h>
#include "obfuscate.h"
#include "Unity/unity.h"
#include "Class.h"
#include "Rect.h"
#include "Bools.h"
#include <math.h>
#include <algorithm>
#include <chrono>
#include "SilentAim.h"


inline static int g_GlHeight, g_GlWidth;

bool Visible_Check(void * player){
    if(player != NULL) {
        void *hitObj = NULL;
        Vector3 cameraLocation = Transform_GetPosition(Component_GetTransform(Camera_main()));
        Vector3 headLocation = Transform_GetPosition(Component_GetTransform(Player_GetHeadCollider(player)));
        return !Physics_Raycast(cameraLocation, headLocation, 12, &hitObj);
    }
    return false;
}

Vector3 GetAdjustedPosition(void* closestEnemy) {
    Vector3 headPos = GetHeadPosition(closestEnemy);
    if (aimPosition == 1) {
        headPos.y += -0.15f;
    } else if (aimPosition == 2) {
        Vector3 hipPos = GetHipPosition(closestEnemy);
        headPos = Vector3::Lerp(headPos, hipPos, 0.5f);
    } else if (aimPosition == 3) {
        headPos = GetHipPosition(closestEnemy);
    }
    return headPos;
}

void* EnemyVisible() {
    float shortestDistance = 9999;
    void* closestEnemy = NULL;

    void* get_MatchGame = Curent_Match();
    void* LocalPlayer = GetLocalPlayer(get_MatchGame);

    if (LocalPlayer != NULL && get_MatchGame != NULL && Enable) {
        MyDictionary* dict = *(MyDictionary**)((uintptr_t)get_MatchGame + ListPlayer);
        if (dict != nullptr && dict->entries != nullptr) {

            void* camera = Camera_main();
            int total = dict->count;

            for (int u = 0; u < total; u++) {
                void* Player = dict->entries->vector[u].value;

                if (Player != NULL && Player != LocalPlayer && !get_isLocalTeam(Player) && !get_IsDieing(Player) && get_isVisible(Player) && get_MaxHP(Player)) {

                    if (AimVisible && !Visible_Check(Player)) continue;

                    Vector3 PlayerPos = getPosition(Player);
                    Vector3 LocalPlayerPos = getPosition(LocalPlayer);

                    Vector3 targetDir = Vector3::Normalized(PlayerPos - LocalPlayerPos);
                    Vector3 forward = GetForward(Component_GetTransform(camera));
                    float dot = Vector3::Dot(forward, targetDir);
                    float angle = Vector3::Angle(targetDir,forward) * 100.0f;

                    if (Fov_Aim < 360.0f) {
                        if (dot <= 0.02f) continue;
                        if (angle > Fov_Aim) continue;
                    }
                    if (angle < shortestDistance) {
                        shortestDistance = angle;
                        closestEnemy = Player;
                    }
                }
            }
        }
    }

    return closestEnemy;
}

float LegitFov = 15.0f;

void AimbotLegitVoid() {
    if (!Enable || !AimbotLegit) return;
    
    void* current_Match = Curent_Match();
    if (!current_Match) return;
        
    void* local_player = GetLocalPlayer(current_Match);
    if (!local_player) return;    
        
    void* closestEnemy = EnemyVisible();
    if (!closestEnemy) return;

    Vector3 enemyLocation = GetAdjustedPosition(closestEnemy);
    Vector3 playerLocation = CameraMain(local_player);
  
    void* currentCollider = *(void**)((uintptr_t)closestEnemy + 0x78);
    void* headCollider = Player_GetHeadCollider(closestEnemy);
    
    if (!headCollider) return;
  
    if (currentCollider != headCollider) {
        static auto lastSwitch = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastSwitch).count();
        
        int minDelay = 50 + (rand() % 100);
        if (elapsed < minDelay) return;
        
        SetAimCollider(closestEnemy, headCollider);
        lastSwitch = now;
    }
}

void Aimbott() {
    if (!Enable) return;

    void* CurrentMatch = Curent_Match();
    if (!CurrentMatch) return;  

    void* local_player = GetLocalPlayer(CurrentMatch);
    if (!local_player) return;  

    void* enemyVisible = EnemyVisible();
    if (!enemyVisible) return;  

    Vector3 enemyLocation = GetAdjustedPosition(enemyVisible);  
    Vector3 playerLocation = CameraMain(local_player);  

    Quaternion currentRotation = GetRotation(Component_GetTransform(Camera_main()));  
    Quaternion targetRotation = GetRotationToLocation(enemyLocation, 0.1f, playerLocation);  

    Quaternion playerLook = GetRotationToLocation(enemyLocation, 0.1f, playerLocation);

    bool isScopeOn = get_IsSighting(local_player);
    bool isFiring = get_IsFiring(local_player);

    if (AimFire && isFiring) set_aim(local_player, playerLook);
    if (AimScope && isScopeOn) set_aim(local_player, playerLook);
    if (AimAuto) set_aim(local_player, playerLook);
}

bool AutoFire = false;

bool (*old_autocharge)(void *instance);
bool autocharge(void *instance) {
    if (instance != NULL) {
        void *CurrentMatch = Curent_Match();
        void *enemy = EnemyVisible();
        void *LocalPlayer = GetLocalPlayer(CurrentMatch);
        void *WeaponHand = GetWeaponOnHand1(LocalPlayer);
        if (AutoFire && enemy && LocalPlayer && !get_IsDieing(LocalPlayer) && isEnemyInRangeWeapon(LocalPlayer, enemy, WeaponHand) && Visible_Check(enemy)) {
            return true;
        }
        return false;
    }
    return old_autocharge(instance);
}

bool FastFire = false;
float fastFireTimer = 0.0f;
bool fastIsFiring = false;

void UpdateFastFire() {
    void *CurrentMatch = Curent_Match();
    void *LocalPlayer = GetLocalPlayer(CurrentMatch);
    void *WeaponHand = GetWeaponOnHand1(LocalPlayer);
    if (!Enable || !CurrentMatch || !LocalPlayer || !WeaponHand) return;
    
    fastFireTimer += ImGui::GetIO().DeltaTime;
    bool manualFiring = get_IsFiring(LocalPlayer);
   
    if (FastFire && LocalPlayer && manualFiring && WeaponHand != nullptr) {
        if (fastFireTimer >= (get_Delay(WeaponHand) * 0.3f)) {
            StartFiring(WeaponHand);
            fastFireTimer = 0.0f;
            fastIsFiring = true;
        }
    } else {
        if (fastFireTimer) {
            StopFire(WeaponHand);
            fastIsFiring = false;
        }
    }
}

bool AutoFireV2 = false;
float FiringDelay = 0.5f;  // << Fire Speed

void UpdateAutoFire() {
    void *CurrentMatch = Curent_Match();
    void *enemy = EnemyVisible();
    void *local_player = GetLocalPlayer(CurrentMatch);
    void *WeaponHand = GetWeaponOnHand1(local_player);
    if (!Enable || !WeaponHand || !enemy || ! local_player || !CurrentMatch) return;
  
    bool IsFiring = get_IsFiring(local_player);  
    static bool isFiring = false;
    static float fireTimer = 0.0f;
    fireTimer += ImGui::GetIO().DeltaTime;
 
    if (AutoFireV2 && enemy && local_player) {
        if (isEnemyInRangeWeapon(local_player, enemy, WeaponHand)) {
            if (fireTimer >= FiringDelay) {
                StartFiring(WeaponHand);
                fireTimer = 0.0f;
                isFiring = true;
            }
        } else {
            if (isFiring) {
                StopFire(WeaponHand);
                isFiring = false;
            }
        }
    } else {
        if (isFiring) {
            StopFire(WeaponHand);
            isFiring = false;
        }
    }
}

bool EnableNightMode = false;
void* originalSkybox = nullptr;
bool skyboxSaved = false;

void BlackSkyUpdate() {
    if (EnableNightMode) {
        if (!skyboxSaved) {
            originalSkybox = get_skybox_Original();
            skyboxSaved = true;
        }
        set_skybox_Null(nullptr);
        set_ambientMode_Black(3);
    } else {
        if (skyboxSaved && originalSkybox) {
            set_skybox_Null(originalSkybox);
            set_ambientMode_Black(0);
            skyboxSaved = false;
            originalSkybox = nullptr;
        }
    }
}

bool EspFire = false;
bool EspFireBlue = false;
bool EspCount = false;
bool EspGrenade = false;
bool EspAName = false;
bool EspAlert = false;

void UpdateIngameEsp() { 
    void* CurrentMatch = Curent_Match();
    if (!CurrentMatch) return;;
    
    void* LocalPlayer = GetLocalPlayer(CurrentMatch);
    if (!LocalPlayer) return;
    
    void* trLocal = Component_GetTransform(LocalPlayer);
    if (!trLocal) return;
    
    void* closestEnemy = EnemyVisible();
        
    if (EnableEsp && Enable) {
        if (CurrentMatch != nullptr && LocalPlayer != nullptr) {
            MyDictionary* players = *(MyDictionary**)((long)CurrentMatch + ListPlayer);
            if (players && players->entries) {
                int count = players->count;
                for (int i = 0; i < count; i++) {
                    DictionaryEntry entry = players->entries->vector[i];
                    if (entry.hashCode >= 0) {
                        void* enemy = entry.value;
                        if (enemy && !get_isLocalTeam(enemy) && !get_IsDieing(enemy) && GetHp(enemy) > 0 && get_MaxHP(enemy) > 0 && get_isVisible(enemy)) {
                            Vector3 LocalBody = GetAttackableCenterWS(LocalPlayer);
                            Vector3 EnemyBody = GetAttackableCenterWS(enemy);
                            void* imo = get_imo(LocalPlayer);
                            if (imo) {
                            
                                if (EspFire) {
                                    set_esp1(imo, LocalBody, EnemyBody, enemy);
                                }
                                if (EspFireBlue) {
                                    set_esp3(imo, LocalBody, EnemyBody);
                                }
                            }
                        }
                    }
                }
            }
        }
    
        if (EspCount) {  
            int enemyCountWorld = 0;  
            int botCountWorld = 0;  
    
            if (CurrentMatch != nullptr) {  
                MyDictionary* players = *(MyDictionary**)((uintptr_t)CurrentMatch + ListPlayer);  
        
                if (players != nullptr && players->entries != nullptr) {  
                    if (players->count > 0 && players->count < 1000) { 
                        for (int i = 0; i < players->count; i++) {  
                            DictionaryEntry entry = players->entries->vector[i];  
                    
                            if (entry.hashCode >= 0) {  
                                void* Player = entry.value;  
                        
                                if (Player != nullptr && Player != LocalPlayer) {  
                                    if (!get_isLocalTeam(Player) && !get_IsDieing(Player) && GetHp(Player) > 0 && get_isVisible(Player)) {  
                                
                                        bool isPlayerBot = *(bool *)((uintptr_t)Player + offset_IsClientBot);  
                                        if (!isPlayerBot) {  
                                            enemyCountWorld++;  
                                        } else {  
                                            botCountWorld++;  
                                        }  
                                    }  
                                }  
                            }  
                        }  
                    }
                }  
            }  

            static int PopupCooldown = 0;  
            if (PopupCooldown <= 0) {  
                monoString *alert = FormatCount(enemyCountWorld, botCountWorld);  
                if (alert != nullptr) {  
                    ShowDynamicPopupMessage(alert);  
                }  
                PopupCooldown = 0;
            } else {  
                PopupCooldown--;  
            }  
        }

    
        Color lineColor = Color(0.686f, 0.0f, 0.0f, 1.0f);
    
        if (EnableEsp && EspGrenade && RenderLine && closestEnemy) {
            Vector3 LocalHead = GetHeadPosition(LocalPlayer);
            Vector3 EnemyHead = GetAdjustedPosition(closestEnemy);
        
            LineRenderer_SetPositionCount(RenderLine, 2);
        
            LineRenderer_SetStartColor(RenderLine, lineColor);
            LineRenderer_SetEndColor(RenderLine, lineColor);
        
            LineRenderer_SetPosition(RenderLine, 0, LocalHead);
            LineRenderer_SetPosition(RenderLine, 1, EnemyHead);
        }           
    
        if (EspAName) {
            static std::chrono::steady_clock::time_point lastPopupTime = std::chrono::steady_clock::now();
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastPopupTime).count();
            if (elapsed >= 1300) {        
                if (closestEnemy != nullptr) {
                    std::string rawName = GetNameFromPlayer(closestEnemy);
                    monoString* enemyName = il2cpp_string_new(rawName.c_str());             
                    if (enemyName != nullptr) {
                        ShowLowPopupMessage(enemyName, 5.0f); 
                    }
                }
                lastPopupTime = now; 
            }
        }
    
        if (EspAlert) {        
            void* uiInstance = CurrentInGameUIScene();          
            if (uiInstance != nullptr) {        
                void* match = Curent_Match();          
                if (match != nullptr) {        
                    void* localPlayer = GetLocalPlayer(match);          
                    if (localPlayer != nullptr) {        
                        void* enemy = EnemyVisible();          
                        if (enemy != nullptr && enemy != localPlayer && !get_isLocalTeam(enemy) && !get_IsDieing(enemy)) {        
                            float distance = Vector3::Distance(getPosition(localPlayer), getPosition(enemy));
                            int curHp = GetHp(enemy);
                            bool isBot = *(bool *)((uintptr_t)enemy + offset_IsClientBot);
                            std::string nameStr = GetNameFromPlayer(enemy);  
                            monoString* nameMono = il2cpp_string_new(nameStr.c_str());  
                            monoString* infoLine = U3DStrFormat(curHp, distance);
                            ShowAssistantText(uiInstance, nameMono, infoLine);
                        }       
                    }        
                }        
            }        
        }
    }
    
    if (CurrentMatch != nullptr && LocalPlayer != nullptr) {
        static auto lastTipTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTipTime).count();
        if (elapsed >= 1500) {
            static monoString* creditStr = il2cpp_string_new("-: * KUYDUM MODS DEMO * :-");
            static monoString* popupStr = il2cpp_string_new("KUYDUM MODS V1.132.X");
            ShowCenterUpTeammateTips(creditStr, 1.9f);
            ShowPopupMessageNoAnim(popupStr, 1.7f);
            lastTipTime = now;
        }
    }
}

int SilentDamage = 100;
struct COW_GamePlay_IHAAMHPPLMG_o;
struct COW_GamePlay_IHAAMHPPLMG_o {
    uint32_t m_Value;
    uint32_t m_ID;
    uint8_t m_TeamID;
    uint8_t m_ShortID;
    uint64_t m_IDMask;
};

struct DamageInfo2_o {
    void *klass;
    void *monitor;
    int32_t BaseDamage;
    int32_t HitColliderType;
    monoString* HitColliderName;
    bool isBackArea;
    COW_GamePlay_IHAAMHPPLMG_o Damager;
    void* Weapon;
    int32_t WeaponDataID;
    Vector3 FirePos;
    Vector3 HitPos;
    Vector3 HitNormal;
    uint8_t SpecialHitType;
    bool ForceNoHeadshot;
    int32_t ExtraInfo;
    MyDictionary *SpecialHitDic;
};

struct PlayerID_MKFEKBKJCKE_o;
struct PlayerID {
    uint32_t NBPDJAAAFBH;
    uint32_t JEDDPHIHGKL;
    uint8_t IOICFFEKAIL;
    uint8_t PHAFNFOFFDB;
    uint64_t BNFAIDHEHOM;
};

struct HitObjectInfo {
    void *klass;
    void *monitor;
    bool m_IsInPool;
    void *HitObject;
    void *HitCollider;
    Vector3 HitLocation;
    Vector3 HitNormal;
    Vector3 RayDir;
    Vector3 StartPosition;
    int32_t Damage;
    float Distance;
    int32_t ActorLayer;
    int32_t HitGroup;
    void *HitPhysicMaterial;
    bool IgnoreHappens;
    bool ViewBlocked;
    struct Vector3 OrigStartPosition;
    uint8_t SpecialHitType;
    uint32_t SpecialHitLevelObjID;
};

#define offset_BodyPart (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("GLLLEDKLLDA"), OBFUSCATE("DNFNNJMHNEK"))


int (*orig_PlayerNetwork_TakeDamage)(void *ClosestEnemy, int baseDamage, PlayerID damager, DamageInfo2_o *damageInfo, int weaponDataID, Vector3 firePos, Vector3 hitPos, monoList<float> *checkParams, void *damagerWeaponDynamicInfo, int damagerVehicleID);
int hook_PlayerNetwork_TakeDamage(void *ClosestEnemy, int baseDamage, PlayerID damager, DamageInfo2_o *damageInfo, int weaponDataID, Vector3 firePos, Vector3 hitPos, monoList<float> *checkParams, void *damagerWeaponDynamicInfo, int damagerVehicleID) {
    
    void* CurrentMatch = Curent_Match();
    void* LocalPlayer = GetLocalPlayer(CurrentMatch);
    
    if (LocalPlayer && ClosestEnemy) {
        firePos = GetHeadPosition(LocalPlayer);
        hitPos = GetHeadPosition(ClosestEnemy);
    }
    if (ClosestEnemy != NULL && Headshot) {
        if (damageInfo != NULL) {
            *(int *)((long) damageInfo + offset_BodyPart) = 1;
        }
    }
    return orig_PlayerNetwork_TakeDamage(ClosestEnemy, baseDamage, damager, damageInfo, weaponDataID, firePos, hitPos, checkParams, damagerWeaponDynamicInfo, damagerVehicleID);
}

int (*old_KOODEKEKFEK1)(void *, HitObjectInfo *);
int KOODEKEKFEK1(void *ist, HitObjectInfo *HitObject) {
    if ((SilentAimv222) && HitObject != nullptr) {
        void *current_match = Curent_Match();
        if (current_match != NULL) {
            void* local_player = GetLocalPlayer(current_match);
            if (local_player != NULL) {
                void* WeaponHand = GetWeaponOnHand1(local_player);
                auto *ClosestEnemy = EnemyVisible();
                
                if (ClosestEnemy != nullptr && isEnemyInRangeWeapon(local_player, ClosestEnemy, WeaponHand)) {
                    Vector3 EnemyLocation = (aimPosition == 0) ? GetHeadPosition(ClosestEnemy) : GetHipPosition(ClosestEnemy);
                    Vector3 PlayerLocation = CameraMain(local_player);
                    HitObject->HitObject = get_gameObject(Player_GetHeadCollider(ClosestEnemy));
                    HitObject->HitCollider = Player_GetHeadCollider(ClosestEnemy);
                    
                    HitObject->HitLocation = EnemyLocation;
                    HitObject->HitNormal = EnemyLocation;
                    HitObject->RayDir = Vector3::Normalized(EnemyLocation - PlayerLocation);
                    HitObject->StartPosition = PlayerLocation;
                    HitObject->OrigStartPosition = PlayerLocation;
                    HitObject->Damage = SilentDamage;
                    HitObject->SpecialHitType = 0;
                    HitObject->HitGroup = 1;
                    HitObject->IgnoreHappens = false;
                    HitObject->ViewBlocked = false;
                }
            }
        }
    }
    return old_KOODEKEKFEK1(ist, HitObject);
}

void dobbyhooks() {
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("LHNJLFOINDO"), 1), (void *) KOODEKEKFEK1,(void **) &old_KOODEKEKFEK1);
}

#include "AimKill.h"    
void (*LateUpdate)(void* Player);
void _LateUpdate(void* Player) {
    if (!LateUpdate) return;

    if (!Player) {
        LateUpdate(Player);
        return;
    }

    void* match = Curent_Match();
    if (!match) {
        LateUpdate(Player);
        return;
    }

    void* local = GetLocalPlayer(match);
    if (!local) {
        LateUpdate(Player);
        return;
    }

    void* localTransform = Component_GetTransform(local);
    if (!localTransform) {
        LateUpdate(Player);
        return;
    }

    void* target = EnemyVisible();
    void *WeaponHand = GetWeaponOnHand1(local);
    
    AimbotLegitVoid();
    Aimbott();
    UpdateAutoFire();
    UpdateFastFire();
    BlackSkyUpdate();
    UpdateIngameEsp();
    
    if (Enable && (UltraKill || AimKill || AimKill360 || AimKillSend || SafeAimkill || AutoKillV2 || AimKillCHM9M9)) {
        RunAimKillMethods(local, target, match);
	}
    
    LateUpdate(Player);
}

static void DrawSkeletonESP(void* closestEnemy, int glHeight) {
    if (!closestEnemy) return;

    void* camera = Camera_main();
    if (!camera) return;

    ImU32 col = ImGui::ColorConvertFloat4ToU32(EnemyColor);
    const float thick = LineSize;

    Vector3 headS  = WorldToScreenPoint(camera, GetHeaPosition1(closestEnemy));
    Vector3 chestS = headS; chestS.y -= 1.5f;
    Vector3 hipS   = WorldToScreenPoint(camera, GetHiPosition(closestEnemy));

    Vector3 lsS = WorldToScreenPoint(camera, GetLeftShoulderPosition(closestEnemy));
    Vector3 leS = WorldToScreenPoint(camera, GetLeftForeArmPosition(closestEnemy));
    Vector3 lhS = WorldToScreenPoint(camera, GetLeftHandPosition1(closestEnemy));
    Vector3 rsS = WorldToScreenPoint(camera, GetRightShoulderPosition(closestEnemy));
    Vector3 reS = WorldToScreenPoint(camera, GetRightForeArmPosition(closestEnemy));
    Vector3 rwS = WorldToScreenPoint(camera, GetRightHandPosition1(closestEnemy));
    Vector3 lcS = WorldToScreenPoint(camera, GetLeftAnklePosition(closestEnemy));
    Vector3 lfS = WorldToScreenPoint(camera, GetLeftToePosition1(closestEnemy));
    Vector3 rcS = WorldToScreenPoint(camera, GetRightAnklePosition(closestEnemy));
    Vector3 rfS = WorldToScreenPoint(camera, GetRightToePosition1(closestEnemy));

    auto toIm = [&](const Vector3& v){
        return ImVec2(v.x, glHeight - v.y);
    };

    ImDrawList* dl = ImGui::GetBackgroundDrawList();

    auto L = [&](Vector3 a, Vector3 b){
        if (valid(a) && valid(b))
        dl->AddLine(toIm(a), toIm(b), col, thick);
    };

    if (valid(headS) && valid(chestS)) {
        ImVec2 neckP = toIm(chestS);
        ImVec2 headP = toIm(headS);

        float dx = headP.x - neckP.x;
        float dy = headP.y - neckP.y;

        ImVec2 extendedHead = ImVec2(neckP.x + (dx * 2.5f), neckP.y + (dy * 2.5f));
        dl->AddLine(neckP, extendedHead, col, thick);
    }

    L(chestS, hipS);

    L(chestS, lsS);
    L(lsS, leS);
    L(leS, lhS);

    L(chestS, rsS);
    L(rsS, reS);
    L(reS, rwS);

    L(hipS, lcS);
    L(lcS, lfS);

    L(hipS, rcS);
    L(rcS, rfS);
}

inline void DrawESP(float screenWidth, float screenHeight) {
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    if (!draw) return;

    if (EnableEsp && Enable) {  
        void* current_Match = Curent_Match();  
        void* local_player = GetLocalPlayer(current_Match);  
        
        if (local_player && current_Match) {  
            MyDictionary* players = *(MyDictionary**)((uintptr_t)current_Match + ListPlayer);  
            void* camera = Camera_main();  

            // 1. เรียกหาเป้าหมายที่กำลังถูก Target อยู่ ณ เฟรมนั้นๆ (เรียกแค่ครั้งเดียวนอกลูปเพื่อลดการกินทรัพยากร)
            void* targetedEnemy = nullptr;
            if (EspTarget) {
                targetedEnemy = EnemyVisible();
            }

            if (players && players->entries && camera) {  
                int total = players->count;  
                for (int u = 0; u < total; u++) {  
                    // ตัวแปรนี้คือผู้เล่นแต่ละคนที่กำลังวนลูปตรวจสอบ
                    void* closestEnemy = players->entries->vector[u].value;  

                    if (closestEnemy && closestEnemy != local_player && get_isVisible(closestEnemy) && !get_isLocalTeam(closestEnemy)) {  
                        Vector3 toePos = getPosition(closestEnemy);  
                        Vector3 toeScreen = WorldToScreenPoint(camera, toePos);      
                        if (toeScreen.z < 1) continue;      

                        Vector3 headPos = toePos + Vector3(0, 1.7f, 0);      
                        Vector3 headScreen = WorldToScreenPoint(camera, headPos);      
                        if (headScreen.z < 1) continue;      

                        float distance = Vector3::Distance(getPosition(local_player), toePos);    

                        float height = abs(headScreen.y - toeScreen.y) * (1.2f / 1.1f);      
                        float width = height * 0.5f;      
                        Rect rect(headScreen.x - width / 2.f, screenHeight - headScreen.y, width, height);      

                        bool isKnocked = get_IsDieing(closestEnemy);      
                        bool isTeammate = get_isLocalTeam(closestEnemy);    
            
                        // กำหนดสีพื้นฐานปกติ
                        ImColor EspColor = isTeammate    
                            ? ImColor(TeamColor)    
                            : (isKnocked ? ImColor(KnockColor) : ImColor(EnemyColor));    

                        // 2. ตรวจสอบว่าถ้าเปิดฟังชั่น EspTarget และผู้เล่นคนนี้คือเป้าหมาย ให้เปลี่ยนสีเป็น TargetColor
                        if (EspTarget && closestEnemy == targetedEnemy) {
                            EspColor = ImColor(TargetColor);
                        }
            
                        if (EspLine) {  
                            ImVec2 startPoint, endPoint;  
      
                            if (LineStyle == 0) {  
                                startPoint = ImVec2(screenWidth * 0.5f, 0.0f);  
                                endPoint   = ImVec2(rect.x + rect.w * 0.5f, rect.y);  
                            } else {  
                                startPoint = ImVec2(screenWidth * 0.5f, screenHeight);  
                                endPoint   = ImVec2(rect.x + rect.w * 0.5f, rect.y + rect.h);  
                            }  

                            draw->AddLine(startPoint, endPoint, EspColor, LineSize);  
                        }                          
                
                        if (EspBox) {    
                            ImColor fillColor = EspColor;    
                            fillColor.Value.x *= 0.75f;    
                            fillColor.Value.y *= 0.75f;    
                            fillColor.Value.z *= 0.75f;    
                            fillColor.Value.w = 0.25f;    

                            ImVec2 min(rect.x, rect.y);    
                            ImVec2 max(rect.x + rect.w, rect.y + rect.h);    

                            if (EspFill)    
                                draw->AddRectFilled(min, max, fillColor, 0.0f);    

                            draw->AddRect(min, max, EspColor, 0.0f, 0, LineSize);    
                        }    
                            
                        if (EspName) {      
                            std::string enemyName = GetNameFromPlayer(closestEnemy);      

                            if (enemyName.empty())      
                            enemyName = "Unknown";      

                            if (enemyName.size() > 999)      
                                enemyName = enemyName.substr(0, 999) + "...";      

                            ImFont* font = ImGui::GetFont();      
                            float scaledFontSize = ImGui::GetFontSize() * EspNameSize;      

                            ImVec2 nameSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, enemyName.c_str());      
                            ImVec2 headPos(rect.x + rect.w * 0.5f, rect.y);      
                            ImVec2 namePos(headPos.x - (nameSize.x * 0.5f), rect.y - nameSize.y - 2.0f);      

                            if (NameStyle == 1) {      
                                draw->AddRectFilled(ImVec2(namePos.x - 3, namePos.y - 2), ImVec2(namePos.x + nameSize.x + 3, namePos.y + nameSize.y + 2), IM_COL32(0, 0, 0, 120), 2.0f);      
                            }  
                             
                            draw->AddText(font, scaledFontSize, namePos, ImColor(NameColor), enemyName.c_str());      
                        }      
                          
                        
                        if (EspWeapon) {    
                            void* weaponPtr = GetWeaponOnHand1(closestEnemy);     

                            if (weaponPtr) {    
                                int weaponId = GetWeaponFromPlayer(weaponPtr);     

                                std::string weaponNameStr = "[ " + GetWeaponNameByID(weaponId) + " ]";    
  
                                ImFont* font = ImGui::GetFont();    
                                float scaledFontSize = ImGui::GetFontSize() * EspWeaponSize;    
    
                                ImVec2 weaponSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, weaponNameStr.c_str());    
 
                                ImVec2 headPos(rect.x + rect.w * 0.5f, rect.y);    
                                float yOffset = 5.0f;    

                                if (EspName) {    
                                    std::string enemyName = GetNameFromPlayer(closestEnemy);    
                                    ImVec2 nameSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, enemyName.c_str());    

                                    yOffset += nameSize.y + 2.0f;    
                                }    

                                ImVec2 weaponPos(headPos.x - (weaponSize.x * 0.5f), rect.y - weaponSize.y - yOffset);    
                                draw->AddText(font, scaledFontSize, weaponPos, ImColor(WeaponColor), weaponNameStr.c_str());    
                            }    
                        }    
                        if (EspDistance) {      
                            char distanceText[32];      
                            sprintf(distanceText, "[ %.1fm ]", distance);      

                            ImFont* font = ImGui::GetFont();      
                            float scaledFontSize = ImGui::GetFontSize() * EspDistSize;      

                            ImVec2 distSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, distanceText);      
                            ImVec2 headPos(rect.x + rect.w * 0.5f, rect.y);      
                            ImVec2 distPos(headPos.x - (distSize.x * 0.5f), rect.y + rect.h + 2.0f);      

                            if (DistStyle == 1) {      
                                draw->AddRectFilled(ImVec2(distPos.x - 3, distPos.y - 2), ImVec2(distPos.x + distSize.x + 3, distPos.y + distSize.y + 2), IM_COL32(0, 0, 0, 120), 2.0f);      
                            }  
                            draw->AddText(font, scaledFontSize, distPos, ImColor(DistColor), distanceText);      
                        }       
          
                        if (EspHealth) {      
                            float maxHealth        = get_MaxHP(closestEnemy);      
                            float currentHealth    = GetHp(closestEnemy);      
                            float healthPercentage = (maxHealth > 0.0f) ? currentHealth / maxHealth : 0.0f;      
                            healthPercentage       = std::clamp(healthPercentage, 0.0f, 1.0f);      

                            ImVec4 colorGreen  = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);      
                            ImVec4 colorYellow = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);      
                            ImVec4 colorRed    = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);      
                            ImVec4 healthColor;      
          
                            if (isKnocked) {      
                                healthColor = colorRed;      
                            } else {      
                                if (healthPercentage > 0.5f) {      
                                    float t = (healthPercentage - 0.5f) / 0.5f;      
                                    healthColor = ImLerp(colorYellow, colorGreen, t);      
                                } else {      
                                    float t = healthPercentage / 0.5f;      
                                    healthColor = ImLerp(colorRed, colorYellow, t);      
                                }      
                            }      

                            float barWidth = 3.5f;      
                            float spacing = 1.0f;      

                            auto DrawHealthBar = [&](float xOffset) {      
                                ImVec2 barPos(xOffset, rect.y);      
                                ImVec2 barSize(barWidth, rect.h * healthPercentage);      

                                draw->AddRectFilled(ImVec2(barPos.x, barPos.y), ImVec2(barPos.x + barWidth, barPos.y + rect.h), ImColor(40, 40, 40, 150));      
                                draw->AddRectFilled(ImVec2(barPos.x, barPos.y + rect.h - barSize.y), ImVec2(barPos.x + barWidth, barPos.y + rect.h), ImColor(healthColor));      
                            };      

                            if (tempLifeStyle == 0) {      
                                DrawHealthBar(rect.x - barWidth - spacing);      
                            } else if (tempLifeStyle == 1) {      
                                DrawHealthBar(rect.x + rect.w + spacing);      
                            }   
                            
                        }      
                        
                        if (EspSkeleton) {        
                            DrawSkeletonESP(closestEnemy, screenHeight);        
                        }        
                    }    
                }  
                
                if (EspFov) {          
                    ImVec2 screenCenter = ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);          
                    draw->AddCircle(screenCenter, Fov_Aim, ImColor(FovColor), 64, LineSize);          
                }  
            }  
        }  
    }
}


