#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <Geode/ui/ScrollLayer.hpp>

using namespace geode::prelude;

struct Entry {
    char const* name;
    char const* creator;
    int id;
    char const* date;
};

// Edit this list to change your progression (top to bottom)
static Entry const LEVELS[] = {
    {"Deadlocked", "Robsvault", 77240630, "8/3/25"},
    {"B", "Motleyorc", 34085027, "6/29/26"},
    {"Nine Circles", "Zobros", 4284013, "8/7/26"},
    {"Future Funk", "JonathanGD", 44062068, "9/8/26"},
    {"Forest Temple", "Michigun", 11402965, "9/12/26"},
    {"Acropolis", "Zobros", 5155022, "11/8/26"},
    {"Cataclysm", "Ggb0y", 3979721, "?/?/??"},
    {"Stalemate", "Nox", 4545425, "?/?/??"},
    {"Acu", "Neigefeu", 61079355, "?/?/??"},
    {"Fun Friday", "Zeronium", 127135884, "?/?/??"},
    {"Hidden In The Sand", "ASBCHazel", 87481937, "?/?/??"},
    {"Crowd Control", "zDeadlox", 69491632, "?/?/??"},
    {"Bloodbath", "Riot", 10565740, "?/?/??"},
};

class ProgressionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(360.f, 280.f)) return false;
        this->setTitle("Current Progression");

        CCSize const view = {320.f, 220.f};
        auto scroll = ScrollLayer::create(view);
        scroll->setPosition({20.f, 20.f});
        m_mainLayer->addChild(scroll);

        int const count = static_cast<int>(std::size(LEVELS));
        float const row = 100.f;
        float const height = row * count;
        auto content = scroll->m_contentLayer;
        content->setContentSize({view.width, height});

        auto text = [&](std::string const& str, char const* font, float scale, float y) {
            auto label = CCLabelBMFont::create(str.c_str(), font);
            label->limitLabelWidth(view.width - 20.f, scale, .1f);
            label->setPosition({view.width / 2, y});
            content->addChild(label);
        };

        for (int i = 0; i < count; i++) {
            auto const& level = LEVELS[i];
            float const top = height - row * i;

            text(level.name, "bigFont.fnt", .65f, top - 13.f);
            text(fmt::format("by {}  -  ID {}", level.creator, level.id), "chatFont.fnt", .6f, top - 32.f);
            text(level.date, "goldFont.fnt", .65f, top - 50.f);

            if (i == count - 1) continue;

            // red arrow pointing down to the next level
            float const x = view.width / 2;
            ccColor4F const red = {1.f, .1f, .1f, 1.f};
            auto arrow = CCDrawNode::create();
            CCPoint shaft[] = {
                {x - 5.f, top - 62.f}, {x + 5.f, top - 62.f},
                {x + 5.f, top - 78.f}, {x - 5.f, top - 78.f}
            };
            CCPoint head[] = {
                {x - 13.f, top - 78.f}, {x + 13.f, top - 78.f}, {x, top - 94.f}
            };
            arrow->drawPolygon(shaft, 4, red, 0.f, red);
            arrow->drawPolygon(head, 3, red, 0.f, red);
            content->addChild(arrow);
        }

        scroll->scrollToTop();
        return true;
    }

public:
    static ProgressionPopup* create() {
        auto popup = new ProgressionPopup;
        if (popup->init()) {
            popup->autorelease();
            return popup;
        }
        delete popup;
        return nullptr;
    }
};

class $modify(ProgressionCreatorLayer, CreatorLayer) {
    bool init() {
        if (!CreatorLayer::init()) return false;

        // fixed spot: right edge, level with the Search button
        CCNode* sprite = CCSprite::create("button.png"_spr);
        if (!sprite) {
            log::warn("button.png failed to load, using a text button");
            sprite = ButtonSprite::create("CP");
        }
        float const size = 60.f;
        sprite->setScale(size / sprite->getContentSize().width);

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(ProgressionCreatorLayer::onProgression)
        );
        button->setID("progression-button"_spr);
        auto const win = CCDirector::get()->getWinSize();
        button->setPosition({win.width - size / 2 - 4.f, win.height / 2 - 90.f});

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->addChild(button);
        this->addChild(menu, 100);
        log::info("Progression button added");
        return true;
    }

    void onProgression(CCObject*) {
        ProgressionPopup::create()->show();
    }
};
