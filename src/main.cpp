#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>

#include "DecorationPlanner.hpp"
#include "StylePresets.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
    constexpr int kDecorationObjectId = 1764;
    constexpr std::size_t kMaxDecorationObjects = 24;

    void showInfo(char const* title, std::string const& message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
}

class $modify(AiAutoDecoEditorUI, EditorUI) {
    struct Fields {
        std::size_t styleIndex = 0;
        CCLabelBMFont* styleLabel = nullptr;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        if (!menu) {
            return true;
        }

        auto styleLabel = CCLabelBMFont::create("STYLE: Ocean", "bigFont.fnt");
        auto buildLabel = CCLabelBMFont::create("AUTO DECO", "bigFont.fnt");
        if (!styleLabel || !buildLabel) {
            return true;
        }

        auto styleButton = CCMenuItemSpriteExtra::create(
            styleLabel,
            this,
            menu_selector(AiAutoDecoEditorUI::onNextStyle)
        );
        auto buildButton = CCMenuItemSpriteExtra::create(
            buildLabel,
            this,
            menu_selector(AiAutoDecoEditorUI::onPreviewDecoration)
        );

        if (!styleButton || !buildButton) {
            return true;
        }

        styleLabel->setScale(0.42f);
        buildLabel->setScale(0.48f);
        styleButton->setPosition(0.f, 18.f);
        buildButton->setPosition(0.f, -10.f);
        menu->addChild(styleButton);
        menu->addChild(buildButton);
        menu->setPosition(winSize.width - 112.f, winSize.height * 0.52f);
        this->addChild(menu, 1000);

        m_fields->styleLabel = styleLabel;
        return true;
    }

    void onNextStyle(CCObject*) {
        m_fields->styleIndex = autodeco::nextStyle(m_fields->styleIndex);
        auto const& style = autodeco::kStyles[m_fields->styleIndex];
        if (m_fields->styleLabel) {
            m_fields->styleLabel->setString((std::string("STYLE: ") + style.name).c_str());
        }
    }

    void onPreviewDecoration(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            showInfo("AiAutoDeco", "Select one or more objects in the editor first. The mod will place small decoration accents around that selection.");
            return;
        }

        auto anchorCount = std::min<std::size_t>(selected->count(), 6);
        auto plannedCount = std::min<std::size_t>(anchorCount * 4, kMaxDecorationObjects);
        auto const& style = autodeco::kStyles[m_fields->styleIndex];
        auto message = fmt::format(
            "Style: {}\nIntensity: 55%\nSelected anchors: {} (up to 6 used)\nPreview: up to {} small, non-colliding accents.\n\nNothing changes until you press Apply.",
            style.name,
            selected->count(),
            plannedCount
        );

        geode::createQuickPopup(
            "AiAutoDeco — Preview",
            message,
            "Cancel",
            "Apply",
            320.f,
            [this](FLAlertLayer*, bool apply) {
                if (apply) {
                    this->applyDecorationPlan();
                }
            }
        );
    }

    void applyDecorationPlan() {
        auto level = LevelEditorLayer::get();
        auto selected = this->getSelectedObjects();
        if (!level || !selected || selected->count() == 0) {
            showInfo("AiAutoDeco", "The selection or editor is no longer available. No changes were made.");
            return;
        }

        std::vector<autodeco::Point> anchors;
        auto anchorCount = std::min<std::size_t>(selected->count(), 6);
        anchors.reserve(anchorCount);
        for (std::size_t i = 0; i < anchorCount; ++i) {
            auto object = typeinfo_cast<GameObject*>(selected->objectAtIndex(i));
            if (object) {
                auto position = object->getPosition();
                anchors.push_back({position.x, position.y});
            }
        }

        auto candidates = autodeco::buildPlan(anchors, kMaxDecorationObjects);
        std::vector<autodeco::Point> safePositions;
        safePositions.reserve(candidates.size());
        for (auto const& point : candidates) {
            if (!level->objectAtPosition({point.x, point.y})) {
                safePositions.push_back(point);
            }
        }

        if (safePositions.empty()) {
            showInfo("AiAutoDeco", "No clear decoration positions were found around the selection. Move or reduce the selection and try again.");
            return;
        }

        auto const& style = autodeco::kStyles[m_fields->styleIndex];
        auto color = ccColor3B{style.red, style.green, style.blue};
        std::size_t placed = 0;
        for (auto const& point : safePositions) {
            auto object = level->createObject(
                kDecorationObjectId,
                {point.x, point.y},
                false
            );
            if (!object) {
                continue;
            }
            object->setObjectColor(color);
            ++placed;
        }

        if (placed == 0) {
            showInfo("AiAutoDeco", "Geode could not create the decoration objects. No objects were added.");
            return;
        }

        showInfo(
            "AiAutoDeco",
            fmt::format("Added {} decoration accents in the {} style. Use the editor's Undo command to remove them.", placed, style.name)
        );
    }
};
