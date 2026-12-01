#pragma once
#include <cstdint>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <optional>
#include <cstddef>
#include <chrono>
#include <vector>
#include <string>
#include <mutex>
#include <codecvt>
#include <locale>

bool Enable = false;

class Vvector3 {
public:
    float X;
    float Y;
    float Z;
    Vvector3() : X(0), Y(0), Z(0) {}
    Vvector3(float x1, float y1, float z1) : X(x1), Y(y1), Z(z1) {}
    Vvector3(const Vvector3 &v);
    ~Vvector3();
};

Vvector3::Vvector3(const Vvector3 &v) : X(v.X), Y(v.Y), Z(v.Z) {}
Vvector3::~Vvector3() {}

#define getRealOffset(offset) AgetAbsoluteAddress("libil2cpp.so",offset)

static uintptr_t libBase;
bool isGameLibLoaded = false;

long AfindLibrary(const char *library) {
    char filename[0xFF] = {0},
    buffer[1024] = {0};
    FILE *fp = NULL;
    long address = 0;
    sprintf(filename, OBFUSCATE("/proc/self/maps"));
    fp = fopen(filename, OBFUSCATE("rt"));
    if (fp == NULL) {
        perror(OBFUSCATE("fopen"));
        goto done;
    }
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strstr(buffer, library)) {
            address = (long) strtoul(buffer, NULL, 16);
            goto done;
        }
    }
    done:
    if (fp) {
        fclose(fp);
    }
    return address;
}

long AClibBase;
long AgetAbsoluteAddress(const char* libraryName, long relativeAddr) {
    if (AClibBase == 0) {
        AClibBase = AfindLibrary(libraryName);
        if (AClibBase == 0) {
            AClibBase = 0;
        }
    }
    return AClibBase + relativeAddr;
}

uintptr_t basePtr12,basePtr13,basePtr14,basePtr15;

__attribute__((visibility("hidden")))
auto LocalizarInderecoBase(const char* lib)
{
    uintptr_t InderecoBase = 0;
    char line[1024];
    char filename[0xFF] = {0};
    sprintf(filename,OBFUSCATE("/proc/self/maps"));
    FILE* fp = fopen(filename, OBFUSCATE("re"));
    if(fp) {
        while(fgets(line, sizeof line, fp)) {
            if(strstr(line, lib)) {
                InderecoBase = std::stoul(line, nullptr, 16);
                return InderecoBase;
            }
        }
    }
    return InderecoBase;
}

__attribute__((visibility("hidden")))
void* getAddressIL2CPP(uintptr_t relativeAddr2, bool recheck2 = false)
{
    while(basePtr13 == 0)
    {
        basePtr13 = LocalizarInderecoBase(OBFUSCATE("libil2cpp.so"));
    }
    if(recheck2)
        basePtr13 = LocalizarInderecoBase(OBFUSCATE("libil2cpp.so"));
    return (void*)(basePtr13 + relativeAddr2);
}

std::string UTF16ToUTF8(const std::u16string& src) {
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> conv;
    return conv.to_bytes(src);
}

monoString *il2cpp_string_new (const char *str){
    static const auto __il2cpp_string_new = (monoString*(*)(const char*))dlsym(dlopen("libil2cpp.so", RTLD_NOLOAD), "il2cpp_string_new");
    return __il2cpp_string_new(str);
}

static Vector3 VecAdd(Vector3 a, Vector3 b) {
    return { a.x + b.x, a.y + b.y, a.z + b.z };
}
static Vector3 VecMul(Vector3 a, float s) {
    return { a.x * s, a.y * s, a.z * s };
}
static bool valid(const Vector3& v) {
    return !isnan(v.x) && !isnan(v.y) && !isnan(v.z) && v.z > 0.0f;
}

#define Class_Camera__get_main (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Camera"), OBFUSCATE("get_main"))
static void *Camera_main() {
    void *(*_Camera_main)(void *nuls) = (void *(*)(void *))(Class_Camera__get_main);
    return _Camera_main(nullptr);
}

#define Class_Input__get_touchCount (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Input"), OBFUSCATE("get_touchCount"))

#define Class_Input__GetTouch (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Input"), OBFUSCATE("GetTouch"), 1)

#define Class_Input__get_mousePosition (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Input"), OBFUSCATE("get_mousePosition"))

#define Class_Screen__get_width (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Screen"), OBFUSCATE("get_width"))
int get_width() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Screen__get_width)();
}

#define Class_Screen__get_height (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Screen"), OBFUSCATE("get_height"))
int get_height() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Screen__get_height)();
}

#define Class_Screen__get_density (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Screen"), OBFUSCATE("get_dpi"))
float get_density() {
    return reinterpret_cast<float(__fastcall *)()>(Class_Screen__get_density)();
}

#define ForWard (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_forward"), 0)

#define Class_Transform__GetPosition Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_position_Injected"), 1)

#define Class_Transform__SetPosition Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("set_position_Injected"), 1)
void SetPosition(void* transform, Vector3 pos) {
    using fn = void (*)(void*, Vector3);
    ((fn)Class_Transform__SetPosition)(transform, pos);
}

#define Class_Camera__get_main (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Camera"), OBFUSCATE("get_main"))

#define Class_Camera__WorldToScreenPoint (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Camera"), OBFUSCATE("WorldToScreenPoint"), 1)
static Vector3 WorldToScreenPoint(void *WorldCam, Vector3 WorldPos) {
    Vector3 (*_WorldToScreenScene)(void* Camera, Vector3 position) = (Vector3 (*)(void*, Vector3)) (Class_Camera__WorldToScreenPoint);
    return _WorldToScreenScene(WorldCam, WorldPos);
}

#define Class_Component__get_transform (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Component"), OBFUSCATE("get_transform"), 0)

#define Class_Transform__get_position (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_position"), 0)
static Vector3 Transform_GetPosition(void *player) {
    Vector3 out = Vector3::zero();
    void (*_Transform_GetPosition)(void *transform, Vector3 * out) = (void (*)(void *, Vector3 *))(Class_Transform__GetPosition);
    _Transform_GetPosition(player, &out);
    return out;
}

#define Class_Transform__Rotation Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_rotation"), 0)

#define Class_Compent__Transform Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Component"), OBFUSCATE("get_transform"), 0)

#define Camera_get_fieldOfView (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Camera", "get_fieldOfView")

#define Camera_set_fieldOfView (uintptr_t) Il2CppGetMethodOffset("UnityEngine.dll", "UnityEngine", "Camera", "set_fieldOfView", 1)

void *get_main() {
    return reinterpret_cast<void *(__fastcall *)()>(Class_Camera__get_main)();
}


float get_fieldOfView() {
    return reinterpret_cast<float(__fastcall *)(void *)>(Camera_get_fieldOfView)(get_main());
}

void *set_fieldOfView(float value) {
    return reinterpret_cast<void *(__fastcall *)(void *, float)>(Camera_set_fieldOfView)(get_main(), value);
}

static void Transform_INTERNAL_SetPosition(void *player, Vvector3 inn) {
    void (*Transform_INTERNAL_SetPosition)(void *transform, Vvector3 in) = (void (*)(void *, Vvector3))(Class_Transform__SetPosition);
    Transform_INTERNAL_SetPosition(player, inn);
}

static Quaternion GetRotation(void* player) {
    Quaternion (*_GetRotation)(void* players) = (Quaternion(*)(void *))(Class_Transform__Rotation);
    return _GetRotation(player);
}


#define Class_Camera__WorldToScreenPoint (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Camera"), OBFUSCATE("WorldToScreenPoint"), 1)

#define Class_Component__get_transform (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Component"), OBFUSCATE("get_transform"), 0)

#define Class_Transform__get_position (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_position"), 0)

#define Class_Transform__Position (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_position"), 0)
Vector3 get_position(void *player) {
    Vector3 (*_get_position)(void *players) = (Vector3 (*)(void *))(Class_Transform__Position);
    return _get_position(player);
}

#define Class_Compent__Transform Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Component"), OBFUSCATE("get_transform"), 0)
static void *Component_GetTransform(void *player) {
    void *(*_Component_GetTransform)(void *component) = (void *(*)(void *))(Class_Compent__Transform);
    return _Component_GetTransform(player);
}

Vector3 getPosition(void *transform) {
    return get_position(Component_GetTransform(transform));
}   

#define ListPlayer (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("JMAGGLCNGIG"), OBFUSCATE("DKCLHINMMFO"))

#define EnemyUpdate (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("LateUpdate"), 0)

#define m_Timer (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("CurrentGameSimulationTimer"), 0)
static void* GetSimulationTimer() {
    void* (*_GetSimulationTimer) () = reinterpret_cast<void* (*)()>(m_Timer);
    return _GetSimulationTimer();
}

#define m_GetTimer (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("GCommon"), OBFUSCATE("TimeService"), OBFUSCATE("get_FixedDeltaTime"), 0)
static float GetTimer(void* timeServiceInstance) {
    using fnGetFixedDelta = float(*)(void*);
    auto _GetTimer = reinterpret_cast<fnGetFixedDelta>(m_GetTimer);
    return _GetTimer(timeServiceInstance);
}

#define m_SetTimer (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("GCommon"), OBFUSCATE("TimeService"), OBFUSCATE("UseFixedDeltaTime"), 1)
static void SetTimer(void* timeServiceInstance, float fixedDelta) {
    using fnSetFixed = void(*)(void*, float);
    auto _set_fixed = reinterpret_cast<fnSetFixed>(m_SetTimer);
    _set_fixed(timeServiceInstance, fixedDelta);
}

#define MainCam (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("MainCameraTransform"))
static Vector3 CameraMain(void* player){
    return get_position(*(void**) ((uint64_t) player + MainCam));
}

#define Match (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("CurrentMatch"), 0)
static void *Curent_Match() {
    void *(*_Curent_Match) (void *nuls) = (void *(*)(void *))(Match);
    return _Curent_Match(NULL);
}

#define Local (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIHudDetectorController"), OBFUSCATE("GetLocalPlayer"), 0)
static void *GetLocalPlayer(void* Game) {
    void *(*_GetLocalPlayer)(void *match) = (void *(*)(void *))(Local);
    return _GetLocalPlayer(Game);
}

#define Visible (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsVisible"), 0)
static bool get_isVisible(void *player) {
    bool (*_get_isVisible)(void *players) = (bool (*)(void *))(Visible);
    return _get_isVisible(player);
}


#define Team (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsLocalTeammate"), 1)
static bool get_isLocalTeam(void *player) {
    bool (*_get_isLocalTeam)(void *players) = (bool (*)(void *))(Team);
    return _get_isLocalTeam(player);
}

#define Die (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_IsDieing"), 0)
static bool get_IsDieing(void *player) {
    bool (*_get_die)(void *players) = (bool (*)(void *))(Die);
    return _get_die(player);
}

#define CurHP (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_CurHP"), 0)
static int GetHp(void* player) {
    int (*_GetHp)(void* players) = (int(*)(void *))(CurHP);
    return _GetHp(player);
}

#define MaxHP (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_MaxHP"), 0)
static int get_MaxHP(void* enemy) {
    int (*_get_MaxHP)(void* player) = (int(*)(void *))(MaxHP);
    return _get_MaxHP(enemy);
}

#define Name (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_NickName"), 0)
static monoString* get_NickName(void *player) {
    monoString* (*_get_NickName)(void *players) = (monoString * (*)(void *))(Name);
    return _get_NickName(player);
}

#define Aim (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("SetAimRotation"), 2)
static void set_aim(void *player, Quaternion look) {
    void (*_set_aim)(void *players, Quaternion lock) = (void (*)(void *, Quaternion))(Aim);
    _set_aim(player, look);
}

#define Scope (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_IsSighting"),0 )
static bool get_IsSighting(void *player) {
    bool (*_get_IsSighting)(void *players) = (bool (*)(void *))(Scope);
    return _get_IsSighting(player);
}

#define Fire (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsFiring"), 0)
static bool get_IsFiring(void *player) {
    bool (*_get_IsFiring)(void *players) = (bool (*)(void *))(Fire);
    return _get_IsFiring(player);
}

#define LocalBool (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsLocalPlayer"), 0)
static bool IsLocal(void *player) {
    bool (*_isMe)(void *players) = (bool (*)(void *))(LocalBool);
    return _isMe(player);
}

#define CarLocal (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("VehicleIAmIn"), 0)
static void *GetLocalCar(void *playerCar) {
    void *(*_Player_get_local)(void *Player) = (void *(*)(void *))(CarLocal);
    return _Player_get_local(playerCar);
}

#define GetCar (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_IsDriver"), 0)
static bool IsDriver(void *player) {
    bool (*_IsDriver)(void *players) = (bool (*)(void *))(GetCar);
    return _IsDriver(player);
}        

#define Head (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("GetHeadTF"), 0)
static void *GetHeadPositions(void *player) {
    void *(*_GetHeadPositions)(void *players) = (void*(*)(void *))(Head);
     return _GetHeadPositions(player);
}

static Vector3 GetHeadPosition(void* player) {
    return get_position(GetHeadPositions(player));
}

#define ForWard (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_forward"), 0)
static Vector3 GetForward(void *player) {
    Vector3 (*_GetForward)(void *players) = (Vector3 (*)(void *))(ForWard);
    return _GetForward(player);
}

#define CharGet (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("mscorlib.dll"), OBFUSCATE("System"), OBFUSCATE("String"), OBFUSCATE("get_Chars"), 1)
char get_Chars(monoString *str, int index){
    char (*_get_Chars)(monoString *str, int index) = (char (*)(monoString *, int))(CharGet);
    return _get_Chars(str, index);
}

#define Team (uintptr_t) Il2CppGetMethodOffset("Assembly-CSharp.dll", "COW.GamePlay", "Player", "IsLocalTeammate", 1)
static bool get_isLocalTeam(void *player, bool isCheckSocial3pEffect) {
    bool (*_get_isLocalTeam)(void *, bool) = (bool (*)(void *, bool))(Team);
    return _get_isLocalTeam(player, isCheckSocial3pEffect);
}

#define m_ShortIDToPlayers (uintptr_t) Il2CppGetFieldOffset("Assembly-CSharp.dll", "COW.GamePlay", "JMAGGLCNGIG", "DKCLHINMMFO")

#define Raycast (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("IPBGFJNGLOH"), OBFUSCATE("FFLLOGJDGOJ"), 4)

static bool Physics_Raycast(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void* collider) {
    bool (*_Physics_Raycast)(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void* collider) = (bool(*)(Vector3, Vector3, unsigned int, void*))(Raycast);
    return _Physics_Raycast(camLocation, headLocation, LayerID, collider);
}

#define Hip (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("GetHipTF"), 0)
static void *GetHipPositions(void *player) {
    void *(*_GetHipPositions)(void *players) = (void*(*)(void *))(Hip);
     return _GetHipPositions(player);
}

static Vector3 GetHipPosition(void* player) {
    return get_position(GetHipPositions(player));
}

#define HeadColider (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_HeadCollider"), 0)
static void *Player_GetHeadCollider(void *player) {
    void *(*_Player_GetHeadCollider)(void *players) = (void *(*)(void *))(HeadColider);
    return _Player_GetHeadCollider(player);
}

#define Time (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Time"), OBFUSCATE("get_deltaTime"), 0)

Vector3 get_mousePosition(void *_this) {
	Vector3 (*_get_mousePosition)(void *_this) = (Vector3 (*)(void *)) (Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Input"), OBFUSCATE("get_mousePosition"), 0));
	return _get_mousePosition(_this);
}

#define offset_isGod (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_IsGod"), 0)
static bool get_God(void *player) {
    bool (*_get_God)(void *players) = (bool (*)(void *))(offset_isGod);
    return _get_God(player);
}

std::string GetNameFromPlayer(void* player) {
    if (!player) return "Player";
    auto get_NickName = (void* (*)(void*))Il2CppGetMethodOffset("Assembly-CSharp.dll","COW.GamePlay","Player","get_NickName",0);
    if (!get_NickName) return "Player";
    void* nickNamePtr = get_NickName(player);
    if (!nickNamePtr) return "Player";
    int length = *(int*)((uintptr_t)nickNamePtr + 0x10);
    if (length <= 0) return "Player";
    std::u16string str16((char16_t*)((uintptr_t)nickNamePtr + 0x14), length);
    return UTF16ToUTF8(str16);
}

#define LAimCollider (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("AttackableEntity"), OBFUSCATE("set_LockedAimingCollider"), 1)
static void SetAimCollider(void* enemy, void* collider) {
    using fnSetCollider = void(*)(void*, void*);
    auto _set_collider = reinterpret_cast<fnSetCollider>(LAimCollider);
    _set_collider(enemy, collider);
}

#define offset_get_Range (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("OEOBPHDFJMO"), 0)
static float get_Range(void *weapon) {
    if (!weapon) return 0.0f;
    auto _get_Range = (float (*)(void *))(offset_get_Range);
    return _get_Range(weapon);
}

bool isEnemyInRangeWeapon(void *player, void *enemy, void* weapon)
{
    if (player != nullptr && enemy != nullptr && weapon != nullptr)
    {
        Vector3 EnemyHeadPosition = GetHeadPosition(enemy);
        Vector3 PlayerHeadPosition = GetHeadPosition(player);
        float distance = Vector3::Distance(PlayerHeadPosition, EnemyHeadPosition);
        float range = get_Range(weapon);

        if (distance <= range) {
            return true;
        }
    }
    return false;
}

static bool IsValid(void* obj) {
    return obj != nullptr; 
}

#define offset_StopFire (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("NFFJEBKJCAK"), 0)
static void StopFire(void *weapon_instance) {
    if (!weapon_instance) return;
    auto _StopFire = (void (*)(void *))(offset_StopFire);
    _StopFire(weapon_instance);
}

#define offset_StartFiringer (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("ALJMFCJMDCF"), 0)
static void StartFiring(void *weapon_instance) {
    if (!weapon_instance) return;
    auto _StartFire = (void (*)(void *))(offset_StartFiringer);
    _StartFire(weapon_instance);
}

#define offset_PlayerNetwork_StartFiring (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StartFiring"), 1)
static void StartFiring(void* player, void* weapon) {
    if (!player || !weapon) return;
    auto fn = reinterpret_cast<void(*)(void*, void*)>(offset_PlayerNetwork_StartFiring);
    fn(player, weapon);
}

#define offset_PlayerNetwork_StopFire (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StopFire"), 1)
static void StopFire(void* player, void* weapon) {
    if (!player || !weapon) return;
    auto fn = reinterpret_cast<void(*)(void*, void*)>(offset_PlayerNetwork_StopFire);
    fn(player, weapon);
}

#define offset_StartWholeBodyFiring (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StartWholeBodyFiring"), 1)
static void StartWholeBodyFiring(void* player, void* weapon) {
    if (!player || !weapon) return;
    auto fn = reinterpret_cast<void(*)(void*, void*)>(offset_StartWholeBodyFiring);
    fn(player, weapon);
}

#define offset_GetWeaponOnHand1 (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("GetWeaponOnHand"), 0)
static void *GetWeaponOnHand1(void *localPlayer) {
    if (!localPlayer) return nullptr;
    auto _GetWeapon = (void *(*)(void *))(offset_GetWeaponOnHand1);
    return _GetWeapon(localPlayer);
}

#define offset_BodyPart (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("GLLLEDKLLDA"), OBFUSCATE("DNFNNJMHNEK"))

#define GameObject Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Component"), OBFUSCATE("get_gameObject"), 0)
void *get_gameObject(void *player) {
    return ((void *(*)(void *))(GameObject))(player);
}

#define offset_get_Delay (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("GGKJGKMMPEH"), 0)
static float get_Delay(void *pthis) {    
    return ((float (*)(void *))(offset_get_Delay))(pthis);
}

int GetWeaponFromPlayer(void* player) {
    if (!player) return 0;
    auto get_WeaponID = (int (*)(void*))Il2CppGetMethodOffset("Assembly-CSharp.dll", "COW.GamePlay", "IEFJGCGOMID", "MJCENIGKEPH", 0);
    if (!get_WeaponID) return 0;
    return get_WeaponID(player);
}

std::string GetWeaponNameByID(int id) {
    switch (id) {
        case 0: return "VECTOR-DOUBLE";
        case 1: return "FIST";
        case 2: return "M4A1";
        case 3: return "USP";
        case 4: return "AWM";
        case 5: return "M1014";
        case 6: return "AK-47";
        case 7: return "UMP";
        case 8: return "MP5";
        case 9: return "DESERT ENGLE";
        case 10: return "G18";
        case 11: return "M14";
        case 12: return "SCAR";
        case 13: return "VSS";
        case 14: return "GROZA";
        case 15: return "MP40";
        case 16: return "PAN";
        case 17: return "PARANG";
        case 18: return "SKS";
        case 19: return "M249";
        case 20: return "M1873";
        case 25: return "M500";
        case 26: return "SVD";
        case 27: return "BAT";
        case 28: return "XM8";
        case 29: return "SPAS12";
        case 30: return "M60";
        case 32: return "P90";
        case 33: return "AN94";
        case 34: return "KATANA";
        case 35: return "CG15";
        case 39: return "PLASMA";
        case 41: return "M1887";
        case 46: return "AUG";
        case 45: return "M82B";
        case 47: return "PARAFAL";
        case 48: return "WOODPECKER";
        case 49: return "VECTOR";
        case 50: return "MAG-7";
        case 51: return "SCYTHE";
        case 54: return "KORD";
        case 55: return "M1917";
        case 56: return "USP-2";
        case 57: return "KINGFISHER";
        case 58: return "MNI UZI";
        case 60: return "MP5-LV1";
        case 61: return "M60-LV1";
        case 63: return "M14-LV1";
        case 65: return "AWM-Y";
        case 70: return "GROZA-X";
        case 71: return "M249-X";
        case 72: return "SVD-Y";
        case 74: return "G36";
        case 75: return "M24";
        case 78: return "HEALING SNIPER";
        case 80: return "M4A1-LV1";
        case 81: return "M4A1-LV2";
        case 82: return "M4A1-LV3";
        case 86: return "CHARGE BUSTER";
        case 88: return "MAC10";
        case 89: return "AC80";
        case 93: return "HEAL PISTOL";
        case 99: return "SHIELD GUN";
        case 100: return "FLAMETHROWER";
        case 119: return "M1887-X";
        case 120: return "MP5-LV2";
        case 121: return "MP5-LV3";
        case 122: return "M60-LV2";
        case 123: return "M60-LV3";
        case 126: return "M14-LV2";
        case 127: return "M14-LV3";
        case 129: return "KAR98K";
        case 131: return "FAMAS";
        case 149: return "FF KNIFE";
        case 150: return "BIZON";
        case 178: return "SCAR-LV1";
        case 179: return "SCAR-LV2";
        case 180: return "SCAR-LV3";
        case 181: return "TROGON";
        case 184: return "M1014-LV1";
        case 185: return "M1014-LV2";
        case 186: return "M1014-LV3";
        case 193: return "AUG-LV1";
        case 194: return "AUG-LV2";
        case 195: return "AUG-LV3";
        case 197: return "VSK94";
        case 228: return "MAC10-LV1";
        case 229: return "MAC10-LV2";
        case 230: return "MAC10-LV3";
        case 601: return "GRENADE";
        case 608: return "FLASH FREEZE";
        case 617: return "GLOO MELTER";
        case 633: return "SVD-Y";
        case 1204: return "GLOO WALL";
        case 21001: return "HEAL PISTOL-Y";
        case 21002: return "M590";
        case 21006: return "WINCHEASTER";
        case 21007: return "WINCHEASTER-LV1";
        case 21008: return "WINCHEASTER-LV2";
        case 21009: return "WINCHEASTER-LV3";
        case 21022: return "THOMPSON";
        case 21020: return "THOMPSON-X";
        case 50015: return "HEAL UAV";
        default: return "Weapon Code : " + std::to_string(id);
    }
}

static auto get_transformm(void *player) {
    auto (*_get_transformm)(void *player) = (void *(*)(void *))(uintptr_t)  Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("GCommon"), OBFUSCATE("TransformNode"), OBFUSCATE("get_transform"), 0);
    return _get_transformm(player);
}
static auto get_positionn(void *obj) {
    auto (*_get_positionn)(void *obj) = (Vector3 (*)(void *))(uintptr_t)  Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Transform"), OBFUSCATE("get_position"), 0);
    return _get_positionn(obj);
}
static Vector3 GetHeaPosition1(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("GBKFHDFCPMD")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRootPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("IIPBIDIBJDK") ));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetSpinePosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("FFFPCADFFGA")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetHiPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("COBFGNOIPMF")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetLeftShoulderPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("FFDPGNIKAEK")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRightShoulderPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"), OBFUSCATE("FOELKAHABCD")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetLeftHandPosition1(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("CLCEEJMGBGE")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRightHandPosition1(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("JLAECGNPCHC")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetLeftToePosition1(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("GMJLIMFHMAE")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRightToePosition1(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("JMHBBGIKBNO")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetLeftForeArmPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("IMLDFGHNLBP")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRightForeArmPosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("DJAOGHBOBOJ")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetLeftAnklePosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"),OBFUSCATE("COW.GamePlay"),OBFUSCATE("Player"),OBFUSCATE("GPIBDOCMHBE")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}
static Vector3 GetRightAnklePosition(void* player) {
    void* node = *(void**)((uintptr_t)player + Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("EMNIJJCEKDD")));
    if (!node) return { NAN, NAN, NAN };
    void* xform = get_transformm(node);
    if (!xform) return { NAN, NAN, NAN };
    return get_positionn(xform);
}

static void set_skybox_Null(void* material) {
    void (*fn)(void*) = (void (*)(void*))Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("RenderSettings"), OBFUSCATE("set_skybox"), 1);
    fn(material);
}

static void* get_skybox_Original() {
    void* (*fn)() = (void* (*)())Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("RenderSettings"), OBFUSCATE("get_skybox"), 0);
    return fn();
}

static void set_ambientMode_Black(int mode) {
    void (*fn)(int) = (void (*)(int))Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("RenderSettings"), OBFUSCATE("set_ambientMode"), 1);
    fn(mode);
}

#define offset_IsClientBot (uintptr_t)Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("IsClientBot"))

#define CenterWS (uintptr_t)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("GetAttackableCenterWS"))
static Vector3 GetAttackableCenterWS(void* player) {
    Vector3 (*_GetAttackableCenterWS)(void*) = (Vector3 (*)(void*))CenterWS;
    return _GetAttackableCenterWS(player);
}

#define Imo (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("GetActiveWeapon"))
static void* get_imo(void* player) {
    void* (*_GetImo)(void* players) = (void* (*)(void*))Imo;
    return _GetImo(player);
}

#define Esp1 (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("GENFKNDFIJH"), 4)
static void set_esp1(void* imo, Vector3 x, Vector3 y, void* obj) {
    void (*_SetEsp1)(void*, Vector3, Vector3, void*) = (void (*)(void*, Vector3, Vector3, void*))Esp1;
    _SetEsp1(imo, x, y, obj);
}

#define PlayGunTrace (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("UGCLevelMiniSentry"), OBFUSCATE("GENFKNDFIJH"), 2)
static void set_esp3(void* imo, Vector3 x, Vector3 y) {
    void (*_set_esp3)(void *imo, Vector3 X, Vector3 Y) = (void (*)(void *, Vector3, Vector3))(PlayGunTrace);
    _set_esp3(imo, x, y);
}

static monoString* FormatCount(int enemy, int bot) {
    char buf[128] = {0};
    sprintf(buf, OBFUSCATE(" Players: %d Bot: %d "), enemy, bot);
    return il2cpp_string_new(buf);
}

#define m_currentUi Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("CurrentInGameUIScene"), 0)
static void* CurrentInGameUIScene() {
    using fnCurrentUIScene = void* (*)();
    auto _CurrentUIScene = reinterpret_cast<fnCurrentUIScene>(m_currentUi);
    return _CurrentUIScene();
}

#define CurrenIScene (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("CurrentUIScene"), 0)
static void *CurrentUIScene() {
    void *(*_CurrentUIScene)(void *nuls) = (void *(*)(void *))(CurrenIScene);
    return _CurrentUIScene(NULL);
}

#define ShowDynamicupMessage (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIInGameScene"), OBFUSCATE("ShowDynamicPopupMessage"), 2)
static void ShowDynamicPopupMessage(monoString *nick) {
    void (*_ShowDynamicPopupMessage)(void *players, monoString * nicks, float duration) = (void (*)(void *, monoString *, float))(ShowDynamicupMessage);
    void *ui = CurrentUIScene();
    if (ui != NULL) {
        _ShowDynamicPopupMessage(ui, nick, 0.1f);
    }
}

#define offset_ShowTeammateTips (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIInGameScene"), OBFUSCATE("ShowCenterUpTeammateTips"), 2)
static void ShowCenterUpTeammateTips(monoString *message, float duration = 3.0f) {
    if (offset_ShowTeammateTips == 0) return;    
    void (*_Show)(void *, monoString *, float) = (void (*)(void *, monoString *, float))(offset_ShowTeammateTips);    
    void *ui = CurrentInGameUIScene(); 
    if (ui != nullptr) {
        _Show(ui, message, duration);
    }
}

#define offset_ShowPopupNoAnim (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIInGameScene"), OBFUSCATE("ShowPopupMessageNoAnim"), 2)
static void ShowPopupMessageNoAnim(monoString *message, float duration = 2.0f) {
    if (offset_ShowPopupNoAnim == 0) return;
    void (*_Show)(void *, monoString *, float) = (void (*)(void *, monoString *, float))(offset_ShowPopupNoAnim);
    void *ui = CurrentInGameUIScene(); 
    if (ui) _Show(ui, message, duration);
}

#define offset_ShowLowPopupMessage (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIInGameScene"), OBFUSCATE("ShowLowPopupMessage"), 2)
static void ShowLowPopupMessage(monoString *message, float duration = 3.0f) {
    if (offset_ShowLowPopupMessage == 0) return;    
    void (*_ShowLowPopupMessage)(void *_this, monoString *msg, float dur) = 
        (void (*)(void *, monoString *, float))(offset_ShowLowPopupMessage);    
    void *ui = CurrentInGameUIScene();     
    if (ui != nullptr) {
        _ShowLowPopupMessage(ui, message, duration);
    }
}

#define m_addTeamHud Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("UIInGameScene"), OBFUSCATE("ShowAssistantText"), 2)
static void ShowAssistantText(void* uiInstance, monoString* playerName, monoString* line) {
    using fnShowAssistantText = void(*)(void*, monoString*, monoString*);
    auto _ShowAssistantText = reinterpret_cast<fnShowAssistantText>(m_addTeamHud);
    if (uiInstance != nullptr) {
        _ShowAssistantText(uiInstance, playerName, line);
    }
}

static monoString* U3DStrFormat(float distance, int hp) {
    char buffer[128] = {0};
    sprintf(buffer, OBFUSCATE("[KUYDUM MODS][HP:%d] distance %.2fm"), hp, distance);
    return il2cpp_string_new(buffer);
}

static monoString* U3DStrPlayer2(float distance, int hp) {
    char buffer[128] = {0};
    sprintf(buffer, OBFUSCATE("[KUYDUM MODS][HP:%d] distance %.2fm"), hp, distance);
    return il2cpp_string_new(buffer);
}

#define offset_set_positionCount (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("LineRenderer"), OBFUSCATE("set_positionCount"), 1)

#define offset_SetPosition (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("LineRenderer"), OBFUSCATE("SetPosition"), 2)

#define offset_set_startColor (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("LineRenderer"), OBFUSCATE("set_startColor"), 1)

#define offset_set_endColor (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("LineRenderer"), OBFUSCATE("set_endColor"), 1)

struct UnityColor {
    float r, g, b, a;
};

static void LineRenderer_SetPositionCount(void* Render, int count) {
    void (*func)(void*, int) = (void (*)(void*, int))offset_set_positionCount;
    func(Render, count);
}
static void LineRenderer_SetPosition(void* Render, int index, Vector3 pos) {
    void (*func)(void*, int, Vector3) = (void (*)(void*, int, Vector3))offset_SetPosition;
    func(Render, index, pos);
}
static void LineRenderer_SetStartColor(void* Render, Color col) {
    void (*func)(void*, Color) = (void (*)(void*, Color))offset_set_startColor;
    func(Render, col);
}
static void LineRenderer_SetEndColor(void* Render, Color col) {
    void (*func)(void*, Color) = (void (*)(void*, Color))offset_set_endColor;
    func(Render, col);
}

void* LineGrenade = nullptr;
void* RenderLine  = nullptr;

void (*UpdateGranada)(void* _this);
void _UpdateGranada(void* _this) {
    if (_this) {
        LineGrenade = _this;
        *(bool*)((uintptr_t)_this + 0x30) = true;   
        RenderLine = *(void**)((uintptr_t)_this + 0x38); 
    }
    UpdateGranada(_this);
}

// Aim Kill
struct WeaponDynamicInfo2_o {
    void *klass;
    void *monitor;
    float BiteArmor;
    int32_t ContinuousFireDamage;
    int32_t DynamicChangeDamage;
    float DynamicDamageRatioBody;
    float DynamicDamageRatioHead;
    float DynamicDamageRatioLimb;
    float BoostDamage;
    float ShieldDamageRatioWeapon;
    float ShieldDamageRatioBody;
    float ShieldDamageRatioHead;
    float ShieldDamageRatioLimb;
};
#define m_get_player_ID (uintptr_t)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_PlayerID"), 0)
struct IHAAMHPPLMG { uint32_t _0; uint32_t _1; uint32_t _2; uint32_t _3; };
static IHAAMHPPLMG Player_GetPlayerID(void* p) {
    if (!p || !m_get_player_ID) return {0,0,0,0};
    auto fn = (IHAAMHPPLMG(*)(void*))m_get_player_ID;
    return fn(p);
}

#define Transform_get_position \
    ((uintptr_t)Il2CppGetMethodOffset("UnityEngine.CoreModule.dll", "UnityEngine", "Transform", "get_position", 0))
#define Transform_set_position \
    ((uintptr_t)Il2CppGetMethodOffset("UnityEngine.CoreModule.dll", "UnityEngine", "Transform", "set_position", 1))

Vector3 GetPosition(void* transform) {
    using fn = Vector3 (*)(void*);
    return ((fn)Transform_get_position)(transform);
}

static inline bool IsPullTargetValid(void *enemy) {
    if (!enemy) return false;
    if (GetHp(enemy) <= 0) return false;
    if (get_IsDieing(enemy)) return false;
    if (!GetHeadPositions(enemy)) return false;
    if (!Component_GetTransform(enemy)) return false;
    return true;
}

#define Dmg_BaseDamage   (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("KOPMDJJKLKH")) //
#define Dmg_ColliderType (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("BGMOAOCFPGM")) //
#define Dmg_PlayerID     (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("BIHCFIINIBK")) //
#define Dmg_WeaponOnHand (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("HBIBDMMOOOK")) //
#define Dmg_FirePos      (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("HOOMBLGOEPL")) //
#define Dmg_HitPos       (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("KEOAMDFAOLM")) //
#define Dmg_WeaponDataId (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HNLIMBLIANL"), OBFUSCATE("NEGABPENICF")) //

#define offset_Weapon_StartFiring (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("ALJMFCJMDCF"), 0)

static void StartFiring2(void* weapon) {
    if (!weapon) return;
    auto fn = reinterpret_cast<void(*)(void*)>(offset_Weapon_StartFiring);
    fn(weapon);
}
#define offset_StartFiring_PN (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StartFiring"), 1)

static void StartFiring_PN(void *player, void *weapon) {
    if (!player || !weapon || !offset_StartFiring_PN) return;
    ((void (*)(void *, void *))offset_StartFiring_PN)(player, weapon);
}
#define offset_StartWholeBodyFiring (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StartWholeBodyFiring"), 1)

#define offset_itemid (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("LGMNCCAPNHJ"), OBFUSCATE("LJIPAJAMCKK"), 0)

static int GetWeaponID(void *weapon) {
    if (!weapon || !offset_itemid) return 0;
    return ((int (*)(void *))offset_itemid)(weapon);
}
#define offset_getdamage (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("KBIFKMJODNA"), 0) //

static int GetDamage(void *weapon) {
    if (!weapon || !offset_getdamage) return 0;
    return ((int (*)(void *))offset_getdamage)(weapon);
}
static inline void *GetPlayerHeadTransform(void *player) {
    if (!player) return nullptr;
    return GetHeadPositions(player);
}
static bool IsVisibleForCoverPull(void *player) {
    if (!IsPullTargetValid(player)) return false;
    void *hitObj = nullptr;
    void *headTF = GetPlayerHeadTransform(player);
    if (!headTF) return false;
    void *match = Curent_Match();
    if (!match) return false;
    void *local = GetLocalPlayer(match);
    if (!local) return false;
    Vector3 enemyHead = GetPosition(headTF);
    Vector3 camPos = CameraMain(local);
    return !Physics_Raycast(camPos, enemyHead, 12, &hitObj);
}
static bool SilentGhostPullV2(void *enemy, float *outBestXZRadius = nullptr, bool apply = true) {
    if (!IsPullTargetValid(enemy)) return false;

    if (IsVisibleForCoverPull(enemy)) {
        if (outBestXZRadius) *outBestXZRadius = 0.0f;
        return true;
    }

    void *enemyTF = Component_GetTransform(enemy);
    if (!enemyTF) return false;

    Vector3 enemyRoot = GetPosition(enemyTF);

    void *headTF = GetPlayerHeadTransform(enemy);
    if (!headTF) return false;

    Vector3 enemyHead = GetPosition(headTF);
    Vector3 headOffset = {
        enemyHead.x - enemyRoot.x,
        enemyHead.y - enemyRoot.y,
        enemyHead.z - enemyRoot.z
    };

    void *match = Curent_Match();
    if (!match) return false;
    void *lp = GetLocalPlayer(match);
    if (!lp) return false;

    void *lpHeadTF = GetPlayerHeadTransform(lp);
    if (!lpHeadTF) return false;

    Vector3 lpHead = GetPosition(lpHeadTF);

    auto testPull = [&](float dx, float dy, float dz) -> bool {
        if (!IsPullTargetValid(enemy)) return false;

        Vector3 newRoot = enemyRoot;
        newRoot.x += dx;
        newRoot.y += dy;
        newRoot.z += dz;

        Vector3 newHead = {
            newRoot.x + headOffset.x,
            newRoot.y + headOffset.y,
            newRoot.z + headOffset.z
        };

        void *hitObj = nullptr;
        if (Physics_Raycast(lpHead, newHead, 12, &hitObj))
            return false;

        if (outBestXZRadius)
            *outBestXZRadius = sqrtf(dx * dx + dz * dz);

        if (apply) {
            void *tf = Component_GetTransform(enemy);
            if (!tf) return false;
            SetPosition(tf, newRoot);
        }
        return true;
    };

    static const float zForward[] = {1.5f, 3.0f, 4.5f, -1.5f, -3.0f, -4.5f};
    for (float z : zForward)
        if (testPull(0, 0, z)) return true;

    static const float xSide[] = {-2.0f, -0.8f, 0.8f, 2.0f, -3.2f, 3.2f};
    for (float x : xSide)
        if (testPull(x, 0, 0)) return true;

    for (float z : zForward) {
        for (float x : xSide) {
            if (testPull(x, 0, z)) return true;
        }
    }

    for (int i = 0; i < 30; i++) {
        float dy = -1.4f - 0.015f * i;
        if (testPull(0, dy, 0)) return true;
    }

    return false;
}

#define offset_PlayerID (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("get_PlayerID"), 0)
IHAAMHPPLMG GetplayerID(void *p) {
    return ((IHAAMHPPLMG(*)(void*))offset_PlayerID)(p);
}
#define offset_POBGKMDJMDC (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("IOKEALMHBKN"), OBFUSCATE("KDCCLEKOOAJ"))
#define offset_LAEMLAPIAFD (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("PIILKNEHNLB"))

static uintptr_t GetWeaponDataId(void *weapon) {
    if (!weapon || !offset_LAEMLAPIAFD || !offset_POBGKMDJMDC) return 0;
    void *inner = *(void **)((uintptr_t)weapon + offset_LAEMLAPIAFD);
    if (!inner) return 0;
    return *(int *)((uintptr_t)inner + offset_POBGKMDJMDC);
}
#define get_timeV (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("UnityEngine.CoreModule.dll"), OBFUSCATE("UnityEngine"), OBFUSCATE("Time"), OBFUSCATE("get_time"), 0)

static float get_time() {
    if (!get_timeV) return 0.f;
    return ((float (*)())get_timeV)();
}

bool IsInDistance(void* localPlayer, void* player, float maxDistance = 114.0f) {

    if (!Enable) return false;

    if (!localPlayer || !player)
        return false;

    Vector3 myPos = getPosition(localPlayer);
    Vector3 enemyPos = getPosition(player);

    return Vector3::Distance(myPos, enemyPos) <= maxDistance;
}
#define offset_SyncSwapWeapon_AK (uintptr_t) Il2CppCreateClassInstance(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("message"), OBFUSCATE("JCJDEFKGGKF"))
#define offset_IHAAMHPPLMG_s (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("message"), OBFUSCATE("JDIHDLDIMCK"), OBFUSCATE("JAOECECKADN"))
#define offset_DGLCOGJJFMI_s (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("message"), OBFUSCATE("JDIHDLDIMCK"), OBFUSCATE("MGLFLFPHBEG"))
#define offset_CFFPIACECIG (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("JAOECECKADN"), OBFUSCATE("DEIPJDIGKIP"), 1)
uint32_t CFFPIACECIG(IHAAMHPPLMG id) {
    return ((uint32_t(*)(IHAAMHPPLMG))offset_CFFPIACECIG)(id);
}
#define uniqueid_weapon (uintptr_t) Il2CppGetFieldOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("DEIPJDIGKIP"), OBFUSCATE("ODFDGMOCJLL"))

static uint32_t GetUniqueID(void *weapon) {
    if (!weapon || !uniqueid_weapon) return 0;
    return *(uint32_t *)((uintptr_t)weapon + uniqueid_weapon);
}
#define OFFSET_GameFacade_Send   (uintptr_t)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("Send"), 4)

static bool GameFacade_SendMsg(uint32_t mid, void* msg, uint8_t opt, bool cache) {
    if (!OFFSET_GameFacade_Send) return false;
    auto fn = (bool(*)(uint32_t,void*,uint8_t,bool))OFFSET_GameFacade_Send;
    return fn(mid, msg, opt, cache);
}
#define offset_GameFacade_Send (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW"), OBFUSCATE("GameFacade"), OBFUSCATE("Send"), 4)
bool GameFacade_Send(uint32_t mid, void *msg, uint8_t opt, bool cache) { return ((bool(*)(uint32_t,void*,uint8_t,bool))offset_GameFacade_Send)(mid,msg,opt,cache); }

static void Syns_SwapWeapon_Impl(void *localPlayer, void *weapon) {
    if (!localPlayer || !weapon) return;
    void *msg = (void *)offset_SyncSwapWeapon_AK;
    if (!msg || !offset_IHAAMHPPLMG_s || !offset_DGLCOGJJFMI_s) return;
    *(uint32_t *)((uintptr_t)msg + offset_IHAAMHPPLMG_s) = CFFPIACECIG(GetplayerID(localPlayer));
    *(uint32_t *)((uintptr_t)msg + offset_DGLCOGJJFMI_s) = GetUniqueID(weapon);
    GameFacade_Send(108, msg, 2, 0);
}

#define offset_StopFire_PN (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("StopFire"), 1)

static void StopFire_PN(void *player, void *weapon) {
    if (!player || !weapon || !offset_StopFire_PN) return;
    ((void (*)(void *, void *))offset_StopFire_PN)(player, weapon);
}
#define offset_Weapon_StopFiring (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("NFFJEBKJCAK"), 0)

static void StopFiring2(void* weapon) {
    if (!weapon) return;
    auto fn = reinterpret_cast<void(*)(void*)>(offset_Weapon_StopFiring);
    fn(weapon);
}
#define offset_GKHECDLGAJA (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("Player"), OBFUSCATE("JGIEOGCGFEP"), 1)

static void *GKHECDLGAJA(void *player, void *hitInfo) {
    if (!player || !hitInfo || !offset_GKHECDLGAJA) return nullptr;
    return ((void *(*)(void *, void *))offset_GKHECDLGAJA)(player, hitInfo);
}
#define offset_LCLHHHKFCFP (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("HBIBDMMOOOK"), OBFUSCATE("NPLMKLBKJPE"), 4)

static void *LCLHHHKFCFP(void *weapon, void *hitObj, void *collider, bool flag, void *dmgInfo) {
    if (!weapon || !offset_LCLHHHKFCFP) return nullptr;
    return ((void *(*)(void *, void *, void *, bool, void *))offset_LCLHHHKFCFP)(weapon, hitObj, collider, flag, dmgInfo);
}
#define offset_Player_TakeDamage (uintptr_t) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE("COW.GamePlay"), OBFUSCATE("PlayerNetwork"), OBFUSCATE("TakeDamage"), 9)

static int Call_Player_TakeDamage(void *enemy, int damage, IHAAMHPPLMG pid, void *dmgInfo, int weaponID, Vector3 firePos, Vector3 hitPos, void *params, void *wdi, uint32_t veh) {
    if (!enemy || !offset_Player_TakeDamage) return 0;
    return ((int (*)(void *, int, IHAAMHPPLMG, void *, int, Vector3, Vector3, void *, void *, uint32_t))offset_Player_TakeDamage)(
        enemy, damage, pid, dmgInfo, weaponID, firePos, hitPos, params, wdi, veh);
}

