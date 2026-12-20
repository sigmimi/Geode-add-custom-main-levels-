#pragma once
#include "CustomLevels.hpp"

// The menu that opens when you press the plus button on a level.
class AddPopup : public geode::Popup {
protected:
    GJGameLevel* m_source = nullptr;
    TextInput* m_nameInput = nullptr;
    TextInput* m_starsInput = nullptr;
    CCLabelBMFont* m_diffLabel = nullptr;
    int m_diff = 5;  // starts on Hard Demon

    bool init(GJGameLevel* level) {
        if (!Popup::init(320.f, 240.f)) return false;
        m_source = level;
        this->setTitle("Add to Main Levels");

        // Name
        m_nameInput = TextInput::create(240.f, "Level name");
        m_nameInput->setMaxCharCount(30);
        m_nameInput->setString(std::string(level->m_levelName));
        m_mainLayer->addChildAtPosition(m_nameInput, Anchor::Center, {0.f, 50.f});

        // Stars
        auto starsLabel = CCLabelBMFont::create("Stars:", "bigFont.fnt");
        starsLabel->setScale(0.6f);
        m_mainLayer->addChildAtPosition(starsLabel, Anchor::Center, {-50.f, 5.f});

        m_starsInput = TextInput::create(70.f, "10");
        m_starsInput->setFilter("0123456789");
        m_starsInput->setMaxCharCount(2);
        m_starsInput->setString("10");
        m_mainLayer->addChildAtPosition(m_starsInput, Anchor::Center, {40.f, 5.f});

        // Difficulty selector (Easy ... Hard Demon)
        m_diffLabel = CCLabelBMFont::create(mlp::difficultyName(m_diff), "bigFont.fnt");
        m_diffLabel->setScale(0.6f);
        m_mainLayer->addChildAtPosition(m_diffLabel, Anchor::Center, {0.f, -35.f});

        auto prevSpr = ButtonSprite::create("<");
        prevSpr->setScale(0.7f);
        auto prevBtn = CCMenuItemSpriteExtra::create(prevSpr, this, menu_selector(AddPopup::onPrev));
        m_buttonMenu->addChildAtPosition(prevBtn, Anchor::Center, {-115.f, -35.f});

        auto nextSpr = ButtonSprite::create(">");
        nextSpr->setScale(0.7f);
        auto nextBtn = CCMenuItemSpriteExtra::create(nextSpr, this, menu_selector(AddPopup::onNext));
        m_buttonMenu->addChildAtPosition(nextBtn, Anchor::Center, {115.f, -35.f});

        // Confirm
        auto okBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Confirm"), this, menu_selector(AddPopup::onConfirm)
        );
        m_buttonMenu->addChildAtPosition(okBtn, Anchor::Center, {0.f, -85.f});

        return true;
    }

    void refreshDifficulty() {
        m_diffLabel->setString(mlp::difficultyName(m_diff));
    }

    void onPrev(CCObject*) {
        m_diff = (m_diff + 5) % 6;
        refreshDifficulty();
    }

    void onNext(CCObject*) {
        m_diff = (m_diff + 1) % 6;
        refreshDifficulty();
    }

    void onConfirm(CCObject*) {
        std::string levelString = m_source->m_levelString;
        if (levelString.empty()) {
            FLAlertLayer::create(
                "No level data",
                "This level has no data yet. Open it (or let it finish downloading) and try again.",
                "OK"
            )->show();
            return;
        }

        std::string name = m_nameInput->getString();
        if (name.find_first_not_of(' ') == std::string::npos) {
            name = std::string(m_source->m_levelName);
        }

        int stars = 10;
        try {
            stars = std::clamp(std::stoi(m_starsInput->getString()), 0, 99);
        } catch (...) {}

        mlp::Entry e;
        e.name = name;
        e.stars = stars;
        e.difficulty = m_diff;
        e.songID = m_source->m_songID;
        e.audioTrack = m_source->m_audioTrack;
        e.levelString = levelString;
        mlp::add(std::move(e));

        FLAlertLayer::create(
            "Added!",
            "The level is now in the main levels list. Restart the main levels screen to see it.",
            "OK"
        )->show();
        this->onClose(nullptr);
    }

public:
    static AddPopup* create(GJGameLevel* level) {
        auto ret = new AddPopup();
        if (ret->init(level)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
