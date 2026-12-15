#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"

int currentRole = -1;
int menuIndex = 0;
bool menuOpen = false;
bool wasDead = false;
bool initialOpened = false;
int copCarIndex = 0;

void ShowMsg(char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(text);
    UI::_DRAW_NOTIFICATION(false, true);
}

void DrawMenuText(char* text, float x, float y, float scale, int r, int g, int b) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, 255);
    UI::SET_TEXT_OUTLINE();
    UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(text);
    UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void ApplySelectedRole(int role, bool respawnTeleport) {
    Hash model = 0;
    if (role == 0) model = GAMEPLAY::GET_HASH_KEY("s_m_y_cop_01");
    else if (role == 1) model = GAMEPLAY::GET_HASH_KEY("s_m_y_swat_01");
    else if (role == 2) model = GAMEPLAY::GET_HASH_KEY("s_m_y_sheriff_01");
    else if (role == 3) model = GAMEPLAY::GET_HASH_KEY("g_m_y_famca_01");
    else if (role == 4) model = GAMEPLAY::GET_HASH_KEY("g_m_y_ballaorig_01");
    else if (role == 5) model = GAMEPLAY::GET_HASH_KEY("a_m_y_business_01");

    if (model != 0 && STREAMING::IS_MODEL_IN_CDIMAGE(model)) {
        STREAMING::REQUEST_MODEL(model);
        int timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 100) {
            SYSTEM::WAIT(10);
            timeout++;
        }
        if (STREAMING::HAS_MODEL_LOADED(model)) {
            PLAYER::SET_PLAYER_MODEL(PLAYER::PLAYER_ID(), model);
            STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
        }
    }

    SYSTEM::WAIT(100);
    Ped ped = PLAYER::PLAYER_PED_ID();
    WEAPON::REMOVE_ALL_PED_WEAPONS(ped, true);

    if (role == 0) {
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_NIGHTSTICK"), 1, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_STUNGUN"), 1, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_COMBATPISTOL"), 250, false, true);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PUMPSHOTGUN"), 100, false, false);
        PED::SET_PED_ARMOUR(ped, 100);
    } else if (role == 1) {
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_CARBINERIFLE"), 300, false, true);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_COMBATPISTOL"), 250, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_SMOKEGRENADE"), 10, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PUMPSHOTGUN"), 100, false, false);
        PED::SET_PED_ARMOUR(ped, 100);
    } else if (role == 2) {
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PISTOL50"), 250, false, true);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PUMPSHOTGUN"), 100, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_STUNGUN"), 1, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_NIGHTSTICK"), 1, false, false);
        PED::SET_PED_ARMOUR(ped, 100);
    } else if (role == 3) {
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_MICROSMG"), 250, false, true);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PISTOL"), 200, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_KNIFE"), 1, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_BAT"), 1, false, false);
        PED::SET_PED_ARMOUR(ped, 50);
    } else if (role == 4) {
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_MINISMG"), 250, false, true);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_HEAVYPISTOL"), 200, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_SWITCHBLADE"), 1, false, false);
        WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_CROWBAR"), 1, false, false);
        PED::SET_PED_ARMOUR(ped, 50);
    }

    if (respawnTeleport && (role == 0 || role == 1 || role == 2)) {
        ENTITY::SET_ENTITY_COORDS(ped, 441.0f, -982.0f, 30.6f, false, false, false, true);
    }
}

void main() {
    SYSTEM::WAIT(4000);
    if (!initialOpened) {
        menuOpen = true;
        initialOpened = true;
        ShowMsg("~g~KurdRP Online Active!~w~ Aim + Reload to toggle Menu.");
    }

    while (true) {
        Ped ped = PLAYER::PLAYER_PED_ID();
        Player player = PLAYER::PLAYER_ID();

        if (ENTITY::IS_ENTITY_DEAD(ped) || PLAYER::IS_PLAYER_DEAD(player)) {
            wasDead = true;
        } else if (wasDead && !CAM::IS_SCREEN_FADED_OUT()) {
            SYSTEM::WAIT(600);
            if (currentRole != -1) {
                ApplySelectedRole(currentRole, true);
                ShowMsg("~b~Role & Weapons Restored!");
            }
            wasDead = false;
        }

        if (CONTROLS::IS_CONTROL_PRESSED(0, 25) && CONTROLS::IS_CONTROL_JUST_PRESSED(0, 45)) {
            menuOpen = !menuOpen;
            SYSTEM::WAIT(200);
        }

        if (menuOpen) {
            CONTROLS::DISABLE_CONTROL_ACTION(0, 27, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 172, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 173, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 201, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 202, true);

            GRAPHICS::DRAW_RECT(0.16f, 0.25f, 0.24f, 0.34f, 15, 15, 25, 215);
            GRAPHICS::DRAW_RECT(0.16f, 0.10f, 0.24f, 0.045f, 20, 90, 200, 240);
            DrawMenuText("CHOOSE YOUR ROLE", 0.06f, 0.085f, 0.42f, 255, 255, 255);

            char* names[6] = {"LSPD Police", "SWAT Team", "Sheriff", "Families Gang", "Ballas Gang", "Civilian"};
            int i = 0;
            while (i < 6) {
                float yPos = 0.14f + (i * 0.042f);
                if (i == menuIndex) {
                    GRAPHICS::DRAW_RECT(0.16f, yPos + 0.012f, 0.22f, 0.036f, 255, 255, 255, 60);
                    DrawMenuText(names[i], 0.06f, yPos, 0.36f, 100, 220, 255);
                } else {
                    DrawMenuText(names[i], 0.06f, yPos, 0.35f, 220, 220, 220);
                }
                i++;
            }

            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 172) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 27)) {
                menuIndex = (menuIndex - 1 + 6) % 6;
                SYSTEM::WAIT(120);
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173)) {
                menuIndex = (menuIndex + 1) % 6;
                SYSTEM::WAIT(120);
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 201)) {
                currentRole = menuIndex;
                menuOpen = false;
                ApplySelectedRole(currentRole, false);
                ShowMsg("~g~Role Selected!");
                SYSTEM::WAIT(200);
            }
            if (CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 202)) {
                menuOpen = false;
                SYSTEM::WAIT(200);
            }
        }

        if (currentRole == 0 || currentRole == 1 || currentRole == 2) {
            float gx = 454.6f;
            float gy = -1017.4f;
            float gz = 28.4f;
            GRAPHICS::DRAW_MARKER(1, gx, gy, gz - 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2.5f, 2.5f, 1.0f, 220, 30, 30, 160, false, false, 2, false, 0, 0, false);

            Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, true);
            float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pos.x, pos.y, pos.z, gx, gy, gz, true);
            if (dist < 3.0f) {
                DrawMenuText("Press ~g~Sprint~w~ for Police Car | ~y~Reload~w~ to Change", 0.32f, 0.85f, 0.38f, 255, 255, 255);
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 45)) {
                    copCarIndex = (copCarIndex + 1) % 4;
                    SYSTEM::WAIT(200);
                }
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 21)) {
                    Hash vHash = GAMEPLAY::GET_HASH_KEY("police");
                    if (copCarIndex == 1) vHash = GAMEPLAY::GET_HASH_KEY("police2");
                    else if (copCarIndex == 2) vHash = GAMEPLAY::GET_HASH_KEY("police3");
                    else if (copCarIndex == 3) vHash = GAMEPLAY::GET_HASH_KEY("riot");

                    STREAMING::REQUEST_MODEL(vHash);
                    int t = 0;
                    while (!STREAMING::HAS_MODEL_LOADED(vHash) && t < 100) {
                        SYSTEM::WAIT(10);
                        t++;
                    }
                    if (STREAMING::HAS_MODEL_LOADED(vHash)) {
                        Vehicle veh = VEHICLE::CREATE_VEHICLE(vHash, gx, gy, gz, 90.0f, true, true);
                        PED::SET_PED_INTO_VEHICLE(ped, veh, -1);
                        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(vHash);
                        ShowMsg("~b~Police Vehicle Spawned!");
                    }
                    SYSTEM::WAIT(500);
                }
            }
        }

        SYSTEM::WAIT(0);
    }
}
