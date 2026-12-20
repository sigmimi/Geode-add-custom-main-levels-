#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace geode::prelude;

// Storage + level building for the levels added to the main list.
namespace mlp {

struct Entry {
    int id = 0;
    int stars = 10;
    int difficulty = 5;   // 0 Easy, 1 Normal, 2 Hard, 3 Harder, 4 Insane, 5 Hard Demon
    int songID = 0;
    int audioTrack = 0;
    std::string name;
    std::string levelString;
};

constexpr int FIRST_ID = 91001;   // fake "main level" ids, far away from the real 1-22

inline const char* difficultyName(int idx) {
    static const char* names[] = {"Easy", "Normal", "Hard", "Harder", "Insane", "Hard Demon"};
    return names[std::clamp(idx, 0, 5)];
}

inline std::string sanitize(std::string s) {
    for (auto& c : s) {
        if (c == '|' || c == '\n' || c == '\r') c = ' ';
    }
    return s;
}

inline std::filesystem::path savePath() {
    return Mod::get()->getSaveDir() / "custom_main_levels.txt";
}

inline std::vector<Entry>& entries() {
    static std::vector<Entry> list;
    static bool loaded = false;
    if (!loaded) {
        loaded = true;
        std::ifstream in(savePath());
        std::string line;
        while (std::getline(in, line)) {
            std::vector<std::string> parts;
            std::stringstream ss(line);
            std::string part;
            while (std::getline(ss, part, '|')) parts.push_back(part);
            if (parts.size() < 7) continue;
            Entry e;
            try {
                e.id = std::stoi(parts[0]);
                e.stars = std::stoi(parts[1]);
                e.difficulty = std::stoi(parts[2]);
                e.songID = std::stoi(parts[3]);
                e.audioTrack = std::stoi(parts[4]);
            } catch (...) {
                continue;
            }
            e.name = parts[5];
            e.levelString = parts[6];
            list.push_back(std::move(e));
        }
    }
    return list;
}

inline void save() {
    std::ofstream out(savePath(), std::ios::trunc);
    for (auto const& e : entries()) {
        out << e.id << '|' << e.stars << '|' << e.difficulty << '|' << e.songID << '|'
            << e.audioTrack << '|' << e.name << '|' << e.levelString << '\n';
    }
}

inline Entry* find(int id) {
    for (auto& e : entries()) {
        if (e.id == id) return &e;
    }
    return nullptr;
}

inline int add(Entry e) {
    int next = FIRST_ID;
    for (auto const& old : entries()) next = std::max(next, old.id + 1);
    e.id = next;
    e.name = sanitize(e.name);
    entries().push_back(std::move(e));
    save();
    return next;
}

// If the level shows the wrong difficulty face, this is the function to adjust.
inline void applyDifficulty(GJGameLevel* level, int idx) {
    if (idx >= 5) {
        level->m_difficulty = static_cast<GJDifficulty>(6);  // Demon
        level->m_demon = 1;
        level->m_demonDifficulty = 0;                        // 0 = Hard Demon
    } else {
        level->m_difficulty = static_cast<GJDifficulty>(idx + 1);  // 1 Easy ... 5 Insane
        level->m_demon = 0;
    }
}

inline GJGameLevel* build(Entry const& e) {
    auto level = GJGameLevel::create();
    level->m_levelID = e.id;
    level->m_levelName = e.name;
    level->m_levelString = e.levelString;
    level->m_levelType = GJLevelType::Local;   // main levels are "local" levels
    level->m_stars = e.stars;
    level->m_audioTrack = e.audioTrack;
    level->m_songID = e.songID;
    applyDifficulty(level, e.difficulty);
    return level;
}

}  // namespace mlp
