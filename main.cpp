#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <algorithm>
#include <functional>

using namespace geode::prelude;

class $modify(KeysEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        this->bind("build-mode", false, [this] { if (m_buildModeBtn) this->toggleMode(m_buildModeBtn); });
        this->bind("edit-mode", false, [this] { if (m_editModeBtn) this->toggleMode(m_editModeBtn); });
        this->bind("delete-mode", false, [this] { if (m_deleteModeBtn) this->toggleMode(m_deleteModeBtn); });
        this->bind("swipe", false, [this] { if (m_swipeBtn) this->toggleSwipe(m_swipeBtn); });
        this->bind("rotate-toggle", false, [this] { if (m_rotateBtn) this->toggleEnableRotate(m_rotateBtn); });
        this->bind("free-move", false, [this] { if (m_freeMoveBtn) this->toggleFreeMove(m_freeMoveBtn); });
        this->bind("snap", false, [this] { if (m_snapBtn) this->toggleSnap(m_snapBtn); });
        this->bind("music", false, [this] { this->onPlayback(nullptr); });
        this->bind("playtest", false, [this] { if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) this->onStopPlaytest(nullptr); else this->onPlaytest(nullptr); });
        this->bind("pause", false, [this] { this->onPause(nullptr); });
        this->bind("level-settings", false, [this] { this->onSettings(nullptr); });
        this->bind("edit-group", false, [this] { this->editGroup(nullptr); });
        this->bind("edit-object", false, [this] { this->editObject(nullptr); });
        this->bind("edit-special", false, [this] { this->editObject2(nullptr); });
        this->bind("edit-color", false, [this] { this->editColor(); });
        this->bind("edit-hsv", false, [this] { this->editHSV(); });
        this->bind("copy", false, [this] { this->onCopy(nullptr); });
        this->bind("paste", false, [this] { this->onPaste(nullptr); });
        this->bind("duplicate", false, [this] { this->onDuplicate(nullptr); });
        this->bind("copy-values", false, [this] { this->onCopyState(nullptr); });
        this->bind("paste-state", false, [this] { this->onPasteState(nullptr); });
        this->bind("paste-color", false, [this] { this->onPasteColor(nullptr); });
        this->bind("delete-selected", false, [this] { this->onDeleteSelected(nullptr); });
        this->bind("undo", true, [this] { this->undoLastAction(nullptr); });
        this->bind("redo", true, [this] { this->redoLastAction(nullptr); });
        this->bind("select-all", false, [this] { this->selectAll(); });
        this->bind("select-all-left", false, [this] { this->selectAllWithDirection(true); });
        this->bind("select-all-right", false, [this] { this->selectAllWithDirection(false); });
        this->bind("deselect", false, [this] { this->deselectAll(); });
        this->bind("group", false, [this] { this->onGroupSticky(nullptr); });
        this->bind("ungroup", false, [this] { this->onUngroupSticky(nullptr); });
        this->bind("layer-next", true, [this] { this->onGroupUp(nullptr); });
        this->bind("layer-prev", true, [this] { this->onGroupDown(nullptr); });
        this->bind("layer-all", false, [this] { this->onGoToBaseLayer(nullptr); });
        this->bind("layer-free", false, [this] { this->onGoToFreeLayer(nullptr); });
        this->bind("layer-lock", false, [this] { this->onLockLayer(nullptr); });
        this->bind("move-left", true, [this] { this->moveObjectCall(EditCommand::Left); });
        this->bind("move-right", true, [this] { this->moveObjectCall(EditCommand::Right); });
        this->bind("move-up", true, [this] { this->moveObjectCall(EditCommand::Up); });
        this->bind("move-down", true, [this] { this->moveObjectCall(EditCommand::Down); });
        this->bind("flip-x", false, [this] { this->transformObjectCall(EditCommand::FlipX); });
        this->bind("flip-y", false, [this] { this->transformObjectCall(EditCommand::FlipY); });
        this->bind("rotate-cw", false, [this] { this->transformObjectCall(EditCommand::RotateCW); });
        this->bind("rotate-ccw", false, [this] { this->transformObjectCall(EditCommand::RotateCCW); });
        this->bind("rotate-cw45", false, [this] { this->transformObjectCall(EditCommand::RotateCW45); });
        this->bind("rotate-ccw45", false, [this] { this->transformObjectCall(EditCommand::RotateCCW45); });
        this->bind("zoom-in", true, [this] { this->changeZoom(0.1f); });
        this->bind("zoom-out", true, [this] { this->changeZoom(-0.1f); });
        return true;
    }

    void bind(char const* key, bool canRepeat, std::function<void()> action) {
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), key),
            [canRepeat, action](Keybind const&, bool down, bool repeat, double) {
                if (down && (canRepeat || !repeat)) action();
            }
        );
    }

    void changeZoom(float step) {
        float zoom = m_editorLayer->m_objectLayer->getScale();
        this->updateZoom(std::clamp(zoom + step, 0.1f, 4.f));
    }
};
