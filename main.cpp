#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LevelTools.hpp>

#include "AddPopup.hpp"

using namespace geode::prelude;

// Adds the "+" button to a level screen.
static void addPlusButton(CCLayer* layer, CCObject* target, SEL_MenuHandler callback) {
    auto sprite = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
    sprite->setScale(0.9f);
    auto btn = CCMenuItemSpriteExtra::create(sprite, target, callback);
    btn->setID("add-main-level-button"_spr);

    // Use the left side menu when Node IDs is installed, otherwise our own menu.
    if (auto menu = typeinfo_cast<CCMenu*>(layer->getChildByID("left-side-menu"))) {
        menu->addChild(btn);
        menu->updateLayout();
    } else {
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        auto winSize = CCDirector::get()->getWinSize();
        btn->setPosition({30.f, winSize.height / 2.f - 40.f});
        menu->addChild(btn);
        layer->addChild(menu, 10);
    }
}

// Plus button on every online / saved level.
class $modify(MLPLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        addPlusButton(this, this, menu_selector(MLPLevelInfoLayer::onAddMain));
        return true;
    }

    void onAddMain(CCObject*) {
        AddPopup::create(m_level)->show();
    }
};

// Plus button on levels in your editor, so you can add them without publishing.
class $modify(MLPEditLevelLayer, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (!EditLevelLayer::init(level)) return false;
        addPlusButton(this, this, menu_selector(MLPEditLevelLayer::onAddMain));
        return true;
    }

    void onAddMain(CCObject*) {
        AddPopup::create(m_level)->show();
    }
};

// Makes the game "know" our added levels and skip the main-level integrity check for them.
class $modify(LevelTools) {
    static GJGameLevel* getLevel(int levelID, bool loadFromSave) {
        if (auto entry = mlp::find(levelID)) {
            return mlp::build(*entry);
        }
        return LevelTools::getLevel(levelID, loadFromSave);
    }

    static bool verifyLevelIntegrity(gd::string levelString, int levelID) {
        if (mlp::find(levelID)) return true;
        return LevelTools::verifyLevelIntegrity(levelString, levelID);
    }
};

// Adds a page for each added level at the end of the main levels list.
class $modify(MLPLevelSelectLayer, LevelSelectLayer) {
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) return false;

        auto const& list = mlp::entries();
        if (list.empty() || !m_scrollLayer) return true;

        // If the game ends the list with a "coming soon" page, insert before it instead.
        int insertAt = m_scrollLayer->getTotalPages();
        for (auto const& entry : list) {
            auto level = LevelTools::getLevel(entry.id, false);
            auto levelPage = LevelPage::create(level);
            m_scrollLayer->addPage(levelPage, insertAt);
            insertAt++;
        }
        return true;
    }
};
