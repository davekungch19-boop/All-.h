#include <android/log.h>
#include <unistd.h>
#include <thread>
#include <limits>
#include <xdl.h>
#include <KittyUtils.h>
#include <KittyMemory.h>
#include <Il2Cpp.h>
#include <SubstrateHook.h>
#include <CydiaSubstrate.h>
#include "Struct/Gui.hpp"
#include <Struct/main.h>
#include "fonts/CascadiaCode.h"
#include "ImGui/Toggle.h"
#include "zygisk.hpp"
//#include "Bypass.h"

int Theme = 0;

ImVec4 RGBA(int r, int g, int b, int a)
{
    return ImVec4(
        r / 255.0f,
        g / 255.0f,
        b / 255.0f,
        a / 255.0f
    );
}

void hack_thread();
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    jvm = vm;
    std::thread(hack_thread).detach();
    return JNI_VERSION_1_6;
}

uintptr_t il2cpp_base = 0;
void *getRealAddr(ulong offset) {
    return reinterpret_cast<void*>(il2cpp_base + offset);
};

bool clearMousePos = true;
bool initImGui = false;
bool g_isMenuVisible = true;

void DrawMenu() {
    if (!g_isMenuVisible) return;
    
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowTitleAlign = ImVec2(0.5f, 0.5f); // จัดข้อความ TitleBar ไว้ตรงกลาง (ปรับตามชอบ)

    if (Theme == 0) {
        ImGui::StyleColorsClassic();
    } else if (Theme == 1) {
        ImGui::StyleColorsLight();
    } else if (Theme == 2) {
        ImGui::StyleColorsDark();
    }

    ImGui::SetNextWindowSize(ImVec2(450, 465), ImGuiCond_Always);

    ImGui::Begin(OBFUSCATE("KUYDUM APK MOD 1.132.1"), &g_isMenuVisible, ImGuiWindowFlags_NoResize);
        
    if (ImGui::BeginTabBar("MenuTabs")) {

        if (ImGui::BeginTabItem("INFO")) {
            ImGui::Spacing();
            ImGui::TextUnformatted("Infomation"); 
                
            ImGui::Checkbox("Enable Function", &Enable);  
            ImGui::Checkbox("India Login", &LogInd);  
                
            const char* themes[] = { "Classic", "Light", "Dark" };
            ImGui::Combo("Theme", &Theme, themes, IM_ARRAYSIZE(themes));
                
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("AIMBOT")) {
            ImGui::Spacing();
            ImGui::TextUnformatted("Aimbot");  
                
            //ImGui::Checkbox("Enble Aimbot", &EnableAim);  
            ImGui::Checkbox("Aim Fire", &AimFire);  
            ImGui::Checkbox("Aim Scope", &AimScope);  
            ImGui::Checkbox("Aim Auto", &AimAuto);  
            ImGui::Checkbox("Aim Visible", &AimVisible);  
            ImGui::Checkbox("Aimbot Legit", &AimbotLegit);  
                 
            ImGui::SliderFloat("Fov", &Fov_Aim, 0.0f, 360.0f, "%.0f");  
                
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("ESP")) {
            ImGui::Spacing();
            
            ImGui::Checkbox("Enble Esp", &EnableEsp);
            
            ImGui::TextUnformatted("Esp Object");      
            ImGui::Separator();
            
            ImGui::Checkbox("Esp Fire", &EspFire);  
            ImGui::Checkbox("Esp FireBlue", &EspFireBlue);  
            ImGui::Checkbox("Esp Count", &EspCount);  
            ImGui::Checkbox("Esp Grenade", &EspGrenade);  
            ImGui::Checkbox("Esp AName", &EspAName);  
            ImGui::Checkbox("Esp Alert", &EspAlert);  
            
            ImGui::TextUnformatted("Esp Draw");  
            ImGui::Separator();
                
            ImGui::Checkbox("Esp Line", &EspLine);  
            ImGui::Checkbox("Esp Box", &EspBox);  
            ImGui::Checkbox("Esp Fill", &EspFill);  
            ImGui::Checkbox("Esp Target", &EspTarget);  
            ImGui::Checkbox("Esp Distance", &EspDistance);  
            ImGui::Checkbox("Esp Name", &EspName);  
            ImGui::Checkbox("Esp Weapon", &EspWeapon);
            ImGui::Checkbox("Esp Health", &EspHealth);  
            ImGui::Checkbox("Esp Skeleton", &EspSkeleton);  
            ImGui::Checkbox("Esp Fov", &EspFov);  
            
            ImGui::Separator();
            
                
            ImGui::SliderFloat("Line Size", &LineSize, 1.0f, 10.0f, "%.1f");
            ImGui::SliderFloat("Name Size", &EspNameSize, 0.0f, 1.0f, "%.2f");
            ImGui::SliderFloat("Dist Size", &EspDistSize, 0.0f, 1.0f, "%.2f");
                
            ImGui::Separator();
            
            const char* lineStyles[] = { "Top", "Bottom" };
            ImGui::Combo("Line Style", &LineStyle, lineStyles, IM_ARRAYSIZE(lineStyles));
            
            const char* nameStyle[] = { "Normal", "Shadow" };
            ImGui::Combo("Name Style", &NameStyle, nameStyle, IM_ARRAYSIZE(nameStyle));
            
            const char* distStyle[] = { "Normal", "Shadow" };
            ImGui::Combo("Dist Style", &DistStyle, distStyle, IM_ARRAYSIZE(distStyle));
            
            const char* hpStyle[] = { "Left", "Right" };
            ImGui::Combo("Health Style", &tempLifeStyle, hpStyle, IM_ARRAYSIZE(hpStyle));

            ImGui::Separator();
            
            ImGui::Columns(2, nullptr, true);

            ImGui::ColorEdit3("##LineColor", (float*)&EnemyColor, ImGuiColorEditFlags_NoInputs);  
            ImGui::SameLine();
            ImGui::Text("Line Color");

            ImGui::NextColumn();

            ImGui::ColorEdit3("##NameColor", (float*)&NameColor, ImGuiColorEditFlags_NoInputs);  
            ImGui::SameLine();
            ImGui::Text("Name Color");

            ImGui::NextColumn();

            ImGui::ColorEdit3("##DistColor", (float*)&DistColor, ImGuiColorEditFlags_NoInputs);  
            ImGui::SameLine();
            ImGui::Text("Dist Color");

            ImGui::NextColumn();

            ImGui::ColorEdit3("##FovColor", (float*)&FovColor, ImGuiColorEditFlags_NoInputs);  
            ImGui::SameLine();
            ImGui::Text("Fov Color"); 

            ImGui::Columns(1);

                
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("CONFIG")) {
            ImGui::Spacing();
            ImGui::TextUnformatted("Config");  
            ImGui::Separator();
                
            //ImGui::Checkbox("Speed Hack", &SpeedHack);  
            ImGui::Checkbox("Reset Guest", &Reset);  
            ImGui::Checkbox("Fast Reload", &FastReloadGuns);  
            ImGui::Checkbox("Fast Swap", &FastSwap);
            ImGui::Checkbox("No Recoil", &IsNoRecoil); 
            ImGui::Checkbox("Night Mode", &EnableNightMode);
            ImGui::Checkbox("Speed Joystick", &SpeedJoystick);
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("EXTRA")) {
            ImGui::Spacing();
            ImGui::TextUnformatted("Extra");  
            
            ImGui::Checkbox("Fast Fire", &FastFire);
            ImGui::Checkbox("Silent Aim", &SilentAim);
            ImGui::Checkbox("Auto Fire", &AutoFire);
            ImGui::Checkbox("Auto Fire V2", &AutoFireV2);
            if (AutoFireV2) { ImGui::SliderFloat("Fire Delay", &FiringDelay, 1.0f, 0.01f, "%.2f"); ImGui::Separator(); }
    
            ImGui::Checkbox("Auto Kill", &AimKillSend);
            //ImGui::Checkbox("UltraKill", &UltraKill);
            //ImGui::Checkbox("Auto Kill", &AimKill1);
           // ImGui::Checkbox("Aim Kill Safe", &SafeAimkill);
          //  ImGui::Checkbox("Aim Kill V2", &AutoKillV2);
            //ImGui::Checkbox("Aim Kill (CHM9M9)", &AimKillCHM9M9);
            
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::End();
}


inline EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy,EGLSurface surface);
inline EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy,EGLSurface surface){
    eglQuerySurface(dpy,surface,EGL_WIDTH,&g_GlWidth);
    eglQuerySurface(dpy,surface,EGL_HEIGHT,&g_GlHeight);
    if(!g_IsSetup){
        prevWidth=g_GlWidth;
        prevHeight=g_GlHeight;
        SetupImgui();
        g_IsSetup=true;
    }

    static bool isTouching=false;
    static float touchStartTime=0.0f;
    ImGuiIO& io=ImGui::GetIO();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(g_GlWidth,g_GlHeight);
    ImGui::NewFrame();

    int touchCount=((int(*)())(Class_Input__get_touchCount))();
    if(touchCount>0){
        UnityEngine_Touch_Fields touch=((UnityEngine_Touch_Fields(*)(int))(Class_Input__GetTouch))(0);
        float reverseY=io.DisplaySize.y-touch.m_Position.fields.y;
        io.MousePos=ImVec2(touch.m_Position.fields.x,reverseY);
        if(!isTouching) touchStartTime=ImGui::GetTime();
        io.MouseDown[0]=true;
        isTouching=true;
    }else{
        if(isTouching&&(ImGui::GetTime()-touchStartTime<0.06f)){
            io.MouseDown[0]=true;
        }else{
            io.MouseDown[0]=false;
            isTouching=false;
        }
    }

    if (EnableEsp) {
        DrawESP(g_GlWidth,g_GlHeight);
    }
    DrawMenu();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return old_eglSwapBuffers(dpy,surface);
}

bool (*get_InSwapWeaponCD)(void* thiz);
bool _get_InSwapWeaponCD(void* thiz) {
    void* CurrentMatch = Curent_Match();
    if (CurrentMatch != nullptr) {
        void* LocalPlayer = GetLocalPlayer(CurrentMatch);
        if (LocalPlayer != nullptr) {
            if (Enable && FastSwap) {
                return false;
            }
        }
    }
    return get_InSwapWeaponCD(thiz);
}

float (*orig_GetReloadSpeed)(void *instance);
float hook_GetReloadSpeed(void *instance) {
    void* CurrentMatch = Curent_Match();
    if (CurrentMatch != nullptr) {
        void* LocalPlayer = GetLocalPlayer(CurrentMatch);
        if (LocalPlayer != nullptr) {
            if (Enable && instance && FastReloadGuns) {
                return 99.0f;
            }
        }
    }
    return orig_GetReloadSpeed(instance);
}

float (*orig_GetWeaponScatterRate)(void* _this, int value);
float hook_GetWeaponScatterRate(void* _this, int value) {
    void* CurrentMatch = Curent_Match();
    if (CurrentMatch != nullptr) {
        void* LocalPlayer = GetLocalPlayer(CurrentMatch);
        if (LocalPlayer != nullptr) {
            if (Enable && IsNoRecoil) {
                return 0.0f;
            }
        }
    }
    return orig_GetWeaponScatterRate(_this, value);
}

int (*orig_ClientVersion)(void* _this);
int hook_ClientVersion(void* _this) {
    void* CurrentMatch = Curent_Match();
    if (!CurrentMatch) {
        void* LocalPlayer = GetLocalPlayer(CurrentMatch);
        if (!LocalPlayer) {    
            if (LogInd) {
                return 3;
            }
        }
    }
    
    return orig_ClientVersion(_this);
}


bool(*_ResetGuest)(void* _this);
bool ResetGuest(void* _this){
    if (_this != NULL) {
        void* CurrentMatch = Curent_Match();
        if (!CurrentMatch) {
            void* LocalPlayer = GetLocalPlayer(CurrentMatch);
            if (!LocalPlayer) {    
                if (Reset) {
                    return true;
                    remove(OBFUSCATE("/storage/emulated/0/com.garena.msdk/guest100067.dat"));
                }
            }
        }
    }
}

bool (*IsFoldWingGliding)(void *player);
bool _IsFoldWingGliding(void *player) {
    if (player != NULL) {
        void* CurrentMatch = Curent_Match();
        if (CurrentMatch != nullptr) {
            void* LocalPlayer = GetLocalPlayer(CurrentMatch);
            if (LocalPlayer != nullptr) {
                if (SpeedJoystick) {
                    return true;
                }
            }
        }
    }
    return IsFoldWingGliding(player);
}
static int (*EAAIGDDHDDD)(...);
static int _EAAIGDDHDDD(void* LIEFAJCMHEP) {
    void* CurrentMatch = Curent_Match();
    if (CurrentMatch != nullptr) {
        void* LocalPlayer = GetLocalPlayer(CurrentMatch);
        if (LocalPlayer != nullptr) {
            if (SpeedJoystick) {
                return 1;
            }
        }
    }
    return EAAIGDDHDDD(LIEFAJCMHEP);
}

typedef unsigned long DWORD;
//static uintptr_t libBase;

inline void StartGUI() {
    void *ptr_eglSwapBuffer = DobbySymbolResolver("/system/lib/libEGL.so", "eglSwapBuffers");
    if (ptr_eglSwapBuffer != nullptr) {
        DobbyHook((void *)ptr_eglSwapBuffer, (void *)hook_eglSwapBuffers, (void **)&old_eglSwapBuffers);
        LOGD("GUI started successfully");
    }
}

void hack_thread() {
    sleep(21);
    pid_t pid = getpid();
    LOGD("Hack Thread initiated for PID: %i", pid);

    do {
        il2cpp_base = get_module_base(pid, "libil2cpp.so");
        sleep(1);
    } while (il2cpp_base == 0);

    LOGD("libil2cpp.so found at address: 0x%" PRIxPTR, il2cpp_base);
    Il2CppAttach();
    InitAimSilentHook();
    //InitBypassHooks();
    
	DobbyHook((void *)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameConfig") , OBFUSCATE("get_ResetGuest"), 0), (void *) ResetGuest, (void **) &_ResetGuest);
	
    DobbyHook((void *)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("UpdateBehavior"), 2), (void*)_LateUpdate, (void**)&LateUpdate);                                               
   
    DobbyHook((void *)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("BHDCJMIBBPC"), 0), (void*)hook_GetReloadSpeed, (void**)&orig_GetReloadSpeed);                                               
   
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_InSwapWeaponCD"), 0), (void*)_get_InSwapWeaponCD, (void**)&get_InSwapWeaponCD);
  
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("ClientUsingVersion"), 0), (void*)hook_ClientVersion, (void**)&orig_ClientVersion);
    
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsWeaponInAutoCharge"), 0), (void *) autocharge, (void **)& old_autocharge);
    
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("KKGDHNJIOOC"), 0), (void *) hook_GetWeaponScatterRate, (void **)& orig_GetWeaponScatterRate);
    
    //DobbyHook((void*)getRealOffset(0x71890), (void*)hook_71890, (void**)&old_71890);

  //  DobbyHook((void*)getRealOffset(0x714F8), (void*)hook_714F8, (void**)&old_714F8);

  //  DobbyHook((void*)getRealOffset(0x71464), (void*)hook_71464, (void**)&old_71464);
    
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsFoldWingGliding"), 0), (void*)_IsFoldWingGliding, (void**)&IsFoldWingGliding);
    
    DobbyHook((void*)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("message"), OBFUSCATE("LMCBHLCPAJD"), OBFUSCATE("EAAIGDDHDDD"), 1), (void*)_EAAIGDDHDDD, (void**)&EAAIGDDHDDD);
    
    dobbyhooks();
    
    StartGUI();
}

// Aim Silent Hook Update OB55

