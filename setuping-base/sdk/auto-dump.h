#pragma once
#include "memory.h"
#include "offsets.h"
#include "decrypt/decryptclass.h"
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <utility>

class dumpiklol {
public:
    memory666* mem;
    dumpiklol(memory666* memory) : mem(memory) {}
    std::vector<std::pair<std::string, std::string>> decs;

    uintptr_t find_pat(section_t sec, const char* pat) {
        if (!sec.b || !sec.s) return 0;
        std::vector<int> bytes = pat_to_bytes(pat);
        std::vector<uint8_t> buf(sec.s);
        if (!mem->read_buf(sec.b, buf.data(), sec.s)) return 0;
        for (size_t i = 0; i < sec.s - bytes.size(); ++i) {
            bool found = true;
            for (size_t j = 0; j < bytes.size(); ++j) {
                if (bytes[j] != -1 && buf[i + j] != bytes[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return sec.b + i;
        }
        return 0;
    }

    void dump_it(module_t ga, module_t up) {
        section_t ga_text = mem->get_text(ga);
        section_t up_text = mem->get_text(up);
        g_offsets.basenetworkable = get_rip(find_pat(ga_text, "48 8B 05 ? ? ? ? 48 8B 88 ? ? ? ? 48 8B 01 48 FF 60 30"), 3, 7, "basenetworkable");
        g_offsets.localplayer = get_rip(find_pat(ga_text, "48 8B 05 ? ? ? ? 48 8B 88 ? ? ? ? 48 8B 01 48 85 C0 74 12"), 3, 7, "localplayer");
        g_offsets.maincamera = get_rip(find_pat(up_text, "48 8B 05 ? ? ? ? 48 8B 88 ? ? ? ? 48 8B 01 48 85 C9 74 15"), 3, 7, "maincamera");
        g_offsets.tod_sky = get_rip(find_pat(ga_text, "48 8B 05 ? ? ? ? 48 8B 80 ? ? ? ? 48 8B 00 48 85 C0 74 15"), 3, 7, "tod_sky");
        
        g_offsets.health = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 5A C0 F2 0F 5A E8", 4, 4, "health");
        g_offsets.displayname = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 12 48 8B 40 10", 3, 4, "displayname");
        g_offsets.userid = get_off(ga_text, "48 8B 80 ? ? ? ? 48 89 44 24 20 48 8B 80", 3, 4, "userid");
        g_offsets.teamid = get_off(ga_text, "8B 80 ? ? ? ? 89 44 24 28 E8 ? ? ? ? 48 8B 4C 24 28", 2, 4, "teamid");
        g_offsets.playerflags = get_off(ga_text, "8B 80 ? ? ? ? A9 ? ? ? ? 74 08", 2, 4, "playerflags");
        g_offsets.modelstate = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 10", 3, 4, "modelstate");
        g_offsets.lifestate = get_off(ga_text, "8B 80 ? ? ? ? 85 C0 75 05 B0 01", 2, 4, "lifestate");
        g_offsets.playermodel = get_off(ga_text, "48 8B 81 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8B 81 ? ? ? ? C3", 3, 4, "playermodel");
        g_offsets.playereyes = get_off(ga_text, "48 8B 80 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8B 80 ? ? ? ? C3", 3, 4, "playereyes");
        g_offsets.playerinventory = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 15 48 8B 40 20", 3, 4, "playerinventory");
        g_offsets.movement = get_off(ga_text, "48 8B 88 ? ? ? ? 48 85 C9 74 05 48 8B 41 18 C3", 3, 4, "movement");
        
        g_offsets.container_main = get_off(ga_text, "48 8B 40 ? 48 8B 48 ? 48 85 C9 74 15", 2, 1, "container_main");
        g_offsets.container_belt = get_off(ga_text, "48 8B 40 ? 48 8B 48 ? 48 85 C9 74 0A", 2, 1, "container_belt");
        g_offsets.container_wear = get_off(ga_text, "48 8B 40 ? 48 8B 48 ? 48 85 C9 74 05", 2, 1, "container_wear");
        g_offsets.item_list = get_off(ga_text, "48 8B 40 ? 48 85 C0 74 0B 48 8B 40 10", 2, 1, "item_list");
        g_offsets.item_uid = get_off(ga_text, "8B 40 ? 89 44 24 30", 2, 1, "item_uid");
        g_offsets.item_amount = get_off(ga_text, "8B 40 ? 85 C0 7E 18", 2, 1, "item_amount");
        g_offsets.item_info = get_off(ga_text, "48 8B 40 ? 48 85 C0 74 08 48 8B 40 18", 2, 1, "item_info");
        g_offsets.held_entity = get_off(ga_text, "48 8B 40 ? C3 CC CC CC CC CC CC CC CC CC CC CC 48 8B 40 ? C3", 2, 1, "held_entity");
        
        g_offsets.base_projectile = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 18", 3, 4, "base_projectile");
        g_offsets.recoil_properties = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 38", 3, 4, "recoil_properties");
        g_offsets.successive_shot_delay = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 5A C0 F2 0F 5A E8", 4, 4, "successive_shot_delay");
        g_offsets.base_spread = get_off(ga_text, "F3 0F 10 88 ? ? ? ? F3 0F 11 4C 24 40", 4, 4, "base_spread");
        g_offsets.spread_cone = get_off(ga_text, "F3 0F 10 90 ? ? ? ? F3 0F 11 54 24 48", 4, 4, "spread_cone");
        g_offsets.projectile_velocity_scale = get_off(ga_text, "F3 0F 10 98 ? ? ? ? F3 0F 11 5C 24 50", 4, 4, "projectile_velocity_scale");
        g_offsets.recoil_yaw_min = get_off(ga_text, "F3 0F 10 40 ? F3 0F 11 44 24 30", 4, 4, "recoil_yaw_min");
        g_offsets.recoil_yaw_max = get_off(ga_text, "F3 0F 10 40 ? F3 0F 11 44 24 34", 4, 4, "recoil_yaw_max");
        g_offsets.recoil_pitch_min = get_off(ga_text, "F3 0F 10 40 ? F3 0F 11 44 24 38", 4, 4, "recoil_pitch_min");
        g_offsets.recoil_pitch_max = get_off(ga_text, "F3 0F 10 40 ? F3 0F 11 44 24 3C", 4, 4, "recoil_pitch_max");
        
        g_offsets.admin_flag = get_off(ga_text, "F7 80 ? ? ? ? ? ? ? ? 74 08 B0 01", 2, 4, "admin_flag");
        g_offsets.flyhack_distance = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 11 44 24 20", 4, 4, "flyhack_distance");
        g_offsets.gravity_multiplier = get_off(ga_text, "F3 0F 10 88 ? ? ? ? F3 0F 11 4C 24 28", 4, 4, "gravity_multiplier");
        g_offsets.jump_time = get_off(ga_text, "F3 0F 10 90 ? ? ? ? F3 0F 11 54 24 30", 4, 4, "jump_time");
        g_offsets.land_time = get_off(ga_text, "F3 0F 10 98 ? ? ? ? F3 0F 11 5C 24 38", 4, 4, "land_time");
        g_offsets.ground_angle = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 11 44 24 40", 4, 4, "ground_angle");
        g_offsets.fov = get_off(up_text, "F3 0F 10 80 ? ? ? ? F3 0F 11 44 24 40", 4, 4, "fov");
        
        g_offsets.position = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 11 44 24 10", 4, 4, "position");
        g_offsets.velocity = get_off(ga_text, "F3 0F 10 88 ? ? ? ? F3 0F 11 4C 24 18", 4, 4, "velocity");
        g_offsets.is_npc = get_off(ga_text, "80 B8 ? ? ? ? ? 74 05 E8", 2, 4, "is_npc");
        g_offsets.is_visible = get_off(ga_text, "80 B8 ? ? ? ? ? 75 05 B0 01", 2, 4, "is_visible");
        g_offsets.bonetransforms = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 38", 3, 4, "bonetransforms");
        
        g_offsets.item_definition = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 10", 3, 4, "item_definition");
        g_offsets.item_name = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 18", 3, 4, "item_name");
        g_offsets.item_shortname = get_off(ga_text, "48 8B 80 ? ? ? ? 48 85 C0 74 05 48 8B 40 20", 3, 4, "item_shortname");
        g_offsets.weapon_repeat_delay = get_off(ga_text, "F3 0F 10 80 ? ? ? ? F3 0F 5A C0 F2 0F 5A E8", 4, 4, "weapon_repeat_delay");
        g_offsets.weapon_automatic = get_off(ga_text, "80 B8 ? ? ? ? ? 74 05 B0 01", 2, 4, "weapon_automatic");
    }

private:
    uintptr_t get_off(section_t sec, const char* pat, uint32_t pos, uint32_t imm_size, const char* name) {
        uintptr_t addr = find_pat(sec, pat);
        if (!addr) {
            std::cout << "miss offsetik: " << name << std::endl;
            return 0;
        }
        uint64_t val64 = 0;
        uint32_t val32 = 0;
        uint8_t val8 = 0;
        uintptr_t result = 0;
        if (imm_size == 4) {
            if (!mem->read_buf(addr + pos, &val32, sizeof(val32))) return 0;
            result = (uintptr_t)val32;
        } else {
            if (!mem->read_buf(addr + pos, &val8, sizeof(val8))) return 0;
            result = (uintptr_t)val8;
        }
        
        uint8_t op = mem->read<uint8_t>(addr + pos + imm_size);
        if (op == 0x35 || op == 0x33) {
            uint32_t k = mem->read<uint32_t>(addr + pos + imm_size + 1);
            read_name_and_store(addr + pos + imm_size + 5, k, name);
            return decrypt666::dec_off(result, k);
        }
        
        return result;
    }

    std::vector<int> pat_to_bytes(const char* pat) {
        std::vector<int> bytes;
        std::string s(pat);
        std::istringstream iss(s);
        std::string t;
        while (iss >> t) {
            if (t == "?" || t == "??") bytes.push_back(-1);
            else bytes.push_back(std::stoi(t, nullptr, 16));
        }
        return bytes;
    }

    uintptr_t get_rip(uintptr_t addr, uint32_t off, uint32_t len, const char* name) {
        if (!addr) {
            std::cout << "miss offsetik: " << name << std::endl;
            return 0;
        }
        int32_t rip_off = mem->read<int32_t>(addr + off);
        uintptr_t res = addr + rip_off + len;
        
        uint8_t op = mem->read<uint8_t>(addr + off + 4);
        if (op == 0x35 || op == 0x33) {
            uint32_t k = mem->read<uint32_t>(addr + off + 5);
            read_name_and_store(addr + off + 9, k, name);
            return decrypt666::dec_off(res, k);
        }
        
        return res;
    }

    void read_name_and_store(uintptr_t start, uint32_t k, const char* tag) {
        for (int i = 0; i < 24; ++i) {
            uint8_t a = mem->read<uint8_t>(start + i);
            uint8_t b = mem->read<uint8_t>(start + i + 1);
            uint8_t c = mem->read<uint8_t>(start + i + 2);
            if (a == 0x48 && b == 0x8D && c == 0x15) {
                int32_t rel = mem->read<int32_t>(start + i + 3);
                uintptr_t p = start + i + 7 + rel;
                std::string out;
                out.resize(128);
                std::vector<uint8_t> buf(128);
                if (!mem->read_buf(p, buf.data(), buf.size())) return;
                size_t n = 0;
                for (; n < buf.size(); ++n) {
                    uint8_t ch = buf[n] ^ (uint8_t)(k & 0xFF);
                    if (ch == 0) break;
                    out[n] = (char)ch;
                }
                out.resize(n);
                if (!out.empty()) decs.emplace_back(std::string(tag), out);
                return;
            }
            if (a == 0x48 && b == 0x8B && c == 0x0D) {
                int32_t rel = mem->read<int32_t>(start + i + 3);
                uintptr_t p = start + i + 7 + rel;
                std::string out;
                out.resize(128);
                std::vector<uint8_t> buf(128);
                if (!mem->read_buf(p, buf.data(), buf.size())) return;
                size_t n = 0;
                for (; n < buf.size(); ++n) {
                    uint8_t ch = buf[n] ^ (uint8_t)(k & 0xFF);
                    if (ch == 0) break;
                    out[n] = (char)ch;
                }
                out.resize(n);
                if (!out.empty()) decs.emplace_back(std::string(tag), out);
                return;
            }
        }
    }
};
