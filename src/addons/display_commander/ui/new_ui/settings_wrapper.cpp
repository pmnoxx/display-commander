#include "settings_wrapper.hpp"
#include "../../config/display_commander_config.hpp"
#include "../../config/global_overrides_file.hpp"
#include "../../display/display_mode/display_controls_settings.hpp"
#include "../../globals.hpp"
#include "../../performance_types.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/srwlock_wrapper.hpp"
#include "../imgui_wrapper_base.hpp"

#include <reshade_imgui.hpp>
#include "../forkawesome.h"

#include <algorithm>
#include <cstdint>
#include <cmath>

// Windows defines min/max as macros, so we need to undefine them
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

namespace ui::new_ui {

// SettingBase implementation
SettingBase::SettingBase(const std::string& key, const std::string& section) : key_(key), section_(section) {}

// FloatSetting implementation
FloatSetting::FloatSetting(const std::string& key, float default_value, float min, float max,
                           const std::string& section, bool preserve_over_max_on_load)
    : SettingBase(key, section), value_(default_value), default_value_(default_value), min_(min), max_(max),
      preserve_over_max_on_load_(preserve_over_max_on_load) {}

void FloatSetting::Load() {
    float loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        if (!std::isfinite(loaded_value) || loaded_value < min_) {
            const float safe_default = std::max(min_, std::min(max_, default_value_));
            value_.store(safe_default);
            Save();
        } else if (loaded_value > max_) {
            if (preserve_over_max_on_load_) {
                value_.store(loaded_value);
            } else {
                const float safe_default = std::max(min_, std::min(max_, default_value_));
                value_.store(safe_default);
                Save();
            }
        } else {
            value_.store(loaded_value);
        }
    } else {
        float effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        const float safe_default = std::max(min_, std::min(max_, effective_default));
        value_.store(safe_default);
    }
}

void FloatSetting::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), value_.load());
}

std::string FloatSetting::GetValueAsString() const { return std::to_string(value_.load()); }

void FloatSetting::SetValue(float value) {
    const float clamped_value = std::max(min_, std::min(max_, value));
    value_.store(clamped_value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// IntSetting implementation
IntSetting::IntSetting(const std::string& key, int default_value, int min, int max, const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value), min_(min), max_(max) {}

void IntSetting::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // If loaded value is out of range, fall back to default
        if (loaded_value < min_ || loaded_value > max_) {
            const int safe_default = std::max(min_, std::min(max_, default_value_));
            value_.store(safe_default);
            Save();
        } else {
            value_.store(loaded_value);
        }
    } else {
        int effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        const int safe_default = std::max(min_, std::min(max_, effective_default));
        value_.store(safe_default);
    }
}

void IntSetting::Save() { display_commander::config::set_config_value(section_.c_str(), key_.c_str(), value_.load()); }

std::string IntSetting::GetValueAsString() const { return std::to_string(value_.load()); }

void IntSetting::SetValue(int value) {
    const int clamped_value = std::max(min_, std::min(max_, value));
    value_.store(clamped_value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// BoolSetting implementation
BoolSetting::BoolSetting(const std::string& key, bool default_value, const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value) {}

void BoolSetting::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // Only accept strict 0/1, otherwise fall back to default
        if (loaded_value == 0 || loaded_value == 1) {
            value_.store(loaded_value != 0);
        } else {
            value_.store(default_value_);
            Save();
        }
    } else {
        bool effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        value_.store(effective_default);
    }
}

void BoolSetting::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), value_.load() ? 1 : 0);
}

std::string BoolSetting::GetValueAsString() const { return value_.load() ? "1" : "0"; }

void BoolSetting::SetValue(bool value) {
    value_.store(value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// OverrideBoolSetting implementation (load from config = override then game, save to global_overrides.toml)
OverrideBoolSetting::OverrideBoolSetting(const std::string& key, bool default_value, const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value) {}

void OverrideBoolSetting::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        if (loaded_value == 0 || loaded_value == 1) {
            value_.store(loaded_value != 0);
        } else {
            value_.store(default_value_);
            Save();
        }
    } else {
        bool effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                              &effective_default);
        value_.store(effective_default);
    }
}

void OverrideBoolSetting::Save() {
    display_commander::config::SetGlobalOverrideValue(key_.c_str(), value_.load() ? "1" : "0");
}

std::string OverrideBoolSetting::GetValueAsString() const { return value_.load() ? "1" : "0"; }

void OverrideBoolSetting::SetValue(bool value) {
    value_.store(value);
    Save();
}

// BoolSettingRef implementation
BoolSettingRef::BoolSettingRef(const std::string& key, std::atomic<bool>& external_ref, bool default_value,
                               const std::string& section)
    : SettingBase(key, section), external_ref_(external_ref), default_value_(default_value) {}

void BoolSettingRef::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // Only accept strict 0/1, otherwise fall back to default
        if (loaded_value == 0 || loaded_value == 1) {
            external_ref_.get().store(loaded_value != 0);
        } else {
            external_ref_.get().store(default_value_);
            Save();
        }
    } else {
        bool effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        external_ref_.get().store(effective_default);
    }
}

void BoolSettingRef::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), external_ref_.get().load() ? 1 : 0);
}

std::string BoolSettingRef::GetValueAsString() const { return external_ref_.get().load() ? "1" : "0"; }

void BoolSettingRef::SetValue(bool value) {
    external_ref_.get().store(value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// FloatSettingRef implementation
FloatSettingRef::FloatSettingRef(const std::string& key, std::atomic<float>& external_ref, float default_value,
                                 float min, float max, const std::string& section)
    : SettingBase(key, section),
      external_ref_(external_ref),
      default_value_(default_value),
      min_(min),
      max_(max),
      dirty_value_(0.0f),
      has_dirty_value_(false) {}

void FloatSettingRef::Load() {
    float loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // If loaded value is invalid (NaN/Inf or out of range), fall back to default
        if (!std::isfinite(loaded_value) || loaded_value < min_ || loaded_value > max_) {
            const float safe_default = std::max(min_, std::min(max_, default_value_));
            external_ref_.get().store(safe_default);
            Save();
        } else {
            external_ref_.get().store(loaded_value);
        }
    } else {
        float effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        external_ref_.get().store(std::max(min_, std::min(max_, effective_default)));
    }
}

void FloatSettingRef::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), external_ref_.get().load());
}

std::string FloatSettingRef::GetValueAsString() const { return std::to_string(external_ref_.get().load()); }

void FloatSettingRef::SetValue(float value) {
    const float clamped_value = std::max(min_, std::min(max_, value));
    external_ref_.get().store(clamped_value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// IntSettingRef implementation
IntSettingRef::IntSettingRef(const std::string& key, std::atomic<int>& external_ref, int default_value, int min,
                             int max, const std::string& section)
    : SettingBase(key, section),
      external_ref_(external_ref),
      default_value_(default_value),
      min_(min),
      max_(max),
      dirty_value_(0),
      has_dirty_value_(false) {}

void IntSettingRef::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // If loaded value is out of range, fall back to default
        if (loaded_value < min_ || loaded_value > max_) {
            const int safe_default = std::max(min_, std::min(max_, default_value_));
            external_ref_.get().store(safe_default);
            Save();
        } else {
            external_ref_.get().store(loaded_value);
        }
    } else {
        int effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        external_ref_.get().store(std::max(min_, std::min(max_, effective_default)));
    }
}

void IntSettingRef::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), external_ref_.get().load());
}

std::string IntSettingRef::GetValueAsString() const { return std::to_string(external_ref_.get().load()); }

void IntSettingRef::SetValue(int value) {
    const int clamped_value = std::max(min_, std::min(max_, value));
    external_ref_.get().store(clamped_value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// ComboSetting implementation
ComboSetting::ComboSetting(const std::string& key, int default_value, const std::vector<const char*>& labels,
                           const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value), labels_(labels) {}

void ComboSetting::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // If loaded index is out of range (e.g., labels changed), fall back to default
        const int max_index = static_cast<int>(labels_.size()) - 1;
        if (loaded_value < 0 || loaded_value > max_index) {
            int safe_default = default_value_;
            if (safe_default < 0) safe_default = 0;
            if (safe_default > max_index) safe_default = std::max(0, max_index);
            value_ = safe_default;
            Save();
        } else {
            value_ = loaded_value;
        }
    } else {
        int effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        const int max_index = static_cast<int>(labels_.size()) - 1;
        value_ = std::max(0, std::min(max_index, effective_default));
    }
}

void ComboSetting::Save() { display_commander::config::set_config_value(section_.c_str(), key_.c_str(), value_); }

std::string ComboSetting::GetValueAsString() const { return std::to_string(value_); }

void ComboSetting::SetValue(int value) {
    value_ = std::max(0, std::min(static_cast<int>(labels_.size()) - 1, value));
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// ComboSettingRef implementation
ComboSettingRef::ComboSettingRef(const std::string& key, std::atomic<int>& external_ref, int default_value,
                                 const std::vector<const char*>& labels, const std::string& section)
    : SettingBase(key, section), external_ref_(external_ref), default_value_(default_value), labels_(labels) {}

void ComboSettingRef::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        // If loaded index is out of range (e.g., labels changed), fall back to default
        const int max_index = static_cast<int>(labels_.size()) - 1;
        if (loaded_value < 0 || loaded_value > max_index) {
            int safe_default = default_value_;
            if (safe_default < 0) safe_default = 0;
            if (safe_default > max_index) safe_default = std::max(0, max_index);
            external_ref_.get().store(safe_default);
            Save();
        } else {
            external_ref_.get().store(loaded_value);
        }
    } else {
        int effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        const int max_index = static_cast<int>(labels_.size()) - 1;
        external_ref_.get().store(std::max(0, std::min(max_index, effective_default)));
    }
}

void ComboSettingRef::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), external_ref_.get().load());
}

std::string ComboSettingRef::GetValueAsString() const { return std::to_string(external_ref_.get().load()); }

void ComboSettingRef::SetValue(int value) {
    int clamped_value = std::max(0, std::min(static_cast<int>(labels_.size()) - 1, value));
    external_ref_.get().store(clamped_value);
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

// ComboSettingEnum implementation
template <typename EnumType>
ComboSettingEnum<EnumType>::ComboSettingEnum(const std::string& key, int default_value,
                                             const std::vector<const char*>& labels, const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value), labels_(labels) {}

template <typename EnumType>
void ComboSettingEnum<EnumType>::Load() {
    int loaded_value;
    if (display_commander::config::get_config_value(section_.c_str(), key_.c_str(), loaded_value)) {
        const int max_index = static_cast<int>(labels_.size()) - 1;
        if (loaded_value < 0 || loaded_value > max_index) {
            int safe_default = default_value_;
            if (safe_default < 0) safe_default = 0;
            if (safe_default > max_index) safe_default = std::max(0, max_index);
            value_ = safe_default;
            Save();
        } else {
            value_ = loaded_value;
        }
    } else {
        int effective_default;
        display_commander::config::get_config_value_or_default(section_.c_str(), key_.c_str(), default_value_,
                                                               &effective_default);
        const int max_index = static_cast<int>(labels_.size()) - 1;
        value_ = std::max(0, std::min(max_index, effective_default));
    }
}

template <typename EnumType>
void ComboSettingEnum<EnumType>::Save() {
    display_commander::config::set_config_value(section_.c_str(), key_.c_str(), value_);
}

template <typename EnumType>
std::string ComboSettingEnum<EnumType>::GetValueAsString() const {
    return std::to_string(value_);
}

template <typename EnumType>
void ComboSettingEnum<EnumType>::SetValue(int value) {
    value_ = std::max(0, std::min(static_cast<int>(labels_.size()) - 1, value));
    Save();
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());
}

// ResolutionPairSetting implementation
ResolutionPairSetting::ResolutionPairSetting(const std::string& key, int default_width, int default_height,
                                             const std::string& section)
    : SettingBase(key, section),
      width_(default_width),
      height_(default_height),
      default_width_(default_width),
      default_height_(default_height) {}

void ResolutionPairSetting::Load() {
    // Load width
    std::string width_key = key_ + "_width";
    int loaded_width;
    if (display_commander::config::get_config_value(section_.c_str(), width_key.c_str(), loaded_width)) {
        width_ = loaded_width;
    } else {
        width_ = default_width_;
    }

    // Load height
    std::string height_key = key_ + "_height";
    int loaded_height;
    if (display_commander::config::get_config_value(section_.c_str(), height_key.c_str(), loaded_height)) {
        height_ = loaded_height;
    } else {
        height_ = default_height_;
    }
}

void ResolutionPairSetting::Save() {
    // Save width
    std::string width_key = key_ + "_width";
    display_commander::config::set_config_value(section_.c_str(), width_key.c_str(), width_);

    // Save height
    std::string height_key = key_ + "_height";
    display_commander::config::set_config_value(section_.c_str(), height_key.c_str(), height_);
}

std::string ResolutionPairSetting::GetValueAsString() const {
    return std::to_string(width_) + "x" + std::to_string(height_);
}

void ResolutionPairSetting::SetResolution(int width, int height) {
    width_ = width;
    height_ = height;
    Save();  // Auto-save when value changes
}

void ResolutionPairSetting::SetCurrentResolution() {
    // Set to 0,0 to indicate "current resolution"
    width_ = 0;
    height_ = 0;
    Save();
}

// RefreshRatePairSetting implementation
RefreshRatePairSetting::RefreshRatePairSetting(const std::string& key, int default_numerator, int default_denominator,
                                               const std::string& section)
    : SettingBase(key, section),
      numerator_(default_numerator),
      denominator_(default_denominator),
      default_numerator_(default_numerator),
      default_denominator_(default_denominator) {}

void RefreshRatePairSetting::Load() {
    // Load numerator
    std::string num_key = key_ + "_num";
    int loaded_numerator;
    if (display_commander::config::get_config_value(section_.c_str(), num_key.c_str(), loaded_numerator)) {
        numerator_ = loaded_numerator;
    } else {
        numerator_ = default_numerator_;
    }

    // Load denominator
    std::string denom_key = key_ + "_denum";
    int loaded_denominator;
    if (display_commander::config::get_config_value(section_.c_str(), denom_key.c_str(), loaded_denominator)) {
        denominator_ = loaded_denominator;
    } else {
        denominator_ = default_denominator_;
    }
}

void RefreshRatePairSetting::Save() {
    // Save numerator
    std::string num_key = key_ + "_num";
    display_commander::config::set_config_value(section_.c_str(), num_key.c_str(), numerator_);

    // Save denominator
    std::string denom_key = key_ + "_denum";
    display_commander::config::set_config_value(section_.c_str(), denom_key.c_str(), denominator_);
}

std::string RefreshRatePairSetting::GetValueAsString() const {
    return std::to_string(numerator_) + "/" + std::to_string(denominator_);
}

void RefreshRatePairSetting::SetRefreshRate(int numerator, int denominator) {
    numerator_ = numerator;
    denominator_ = denominator;
    Save();  // Auto-save when value changes
}

void RefreshRatePairSetting::SetCurrentRefreshRate() {
    // Set to 0,0 to indicate "current refresh rate"
    numerator_ = 0;
    denominator_ = 0;
    Save();
}

double RefreshRatePairSetting::GetHz() const {
    if (denominator_ == 0) {
        return 0.0;  // Current refresh rate
    }
    return static_cast<double>(numerator_) / static_cast<double>(denominator_);
}

namespace {

/** Same vertical size as ImGui::GetFrameHeight() so icon-only reset controls align with sliders and glyphs are not clipped. */
float ResetToDefaultButtonExtent(display_commander::ui::IImGuiWrapper& imgui) {
    const ImGuiStyle& st = imgui.GetStyle();
    return imgui.GetTextLineHeight() + (st.FramePadding.y * 2.0f);
}

}  // namespace

// Wrapper function implementations

// A number typed in after Ctrl+click counts when the field is left: "144" would be 1 and 14 on the way.
// Escape keeps the old one. Call it right after the slider; returns whether the value is to be stored now.
template <typename T>
static bool TakeTypedNumber(const void* setting, T* value, bool changed, display_commander::ui::IImGuiWrapper& imgui) {
    static const void* s_typing = nullptr;
    static T s_typed{};
    const bool typing = imgui.IsItemActive() && imgui.GetIO().WantTextInput;
    if (typing) {
        if (changed) {
            s_typing = setting;
            s_typed = *value;
        }
        return false;
    }
    if (s_typing != setting) return changed;
    s_typing = nullptr;
    if (imgui.IsKeyPressed(ImGuiKey_Escape)) return false;
    if (!changed) *value = s_typed;
    return true;
}

bool SliderFloatSetting(FloatSetting& setting, const char* label, const char* format,
                        display_commander::ui::IImGuiWrapper& imgui) {
    imgui.BeginGroup();
    float value = setting.GetValue();
    bool changed = imgui.SliderFloat(label, &value, setting.GetMin(), setting.GetMax(), format);
    changed = TakeTypedNumber(&setting, &value, changed, imgui);
    if (changed) {
        setting.SetValue(value);
    }
    float current = setting.GetValue();
    float def = setting.GetDefaultValue();
    if (fabsf(current - def) > 1e-6f) {
        imgui.SameLine();
        imgui.BeginGroup();
        imgui.PushID(static_cast<int>(reinterpret_cast<uintptr_t>(&setting)));
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%.3f)", def);
        }
        imgui.PopID();
        imgui.EndGroup();
    }
    imgui.EndGroup();
    return changed;
}

bool SliderIntSetting(IntSetting& setting, const char* label, const char* format,
                      display_commander::ui::IImGuiWrapper& imgui) {
    imgui.BeginGroup();
    int value = setting.GetValue();
    bool changed = imgui.SliderInt(label, &value, setting.GetMin(), setting.GetMax(), format);
    changed = TakeTypedNumber(&setting, &value, changed, imgui);
    if (changed) {
        setting.SetValue(value);
    }
    int current = setting.GetValue();
    int def = setting.GetDefaultValue();
    if (current != def) {
        imgui.SameLine();
        imgui.BeginGroup();
        imgui.PushID(static_cast<int>(reinterpret_cast<uintptr_t>(&setting)));
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%d)", def);
        }
        imgui.PopID();
        imgui.EndGroup();
    }
    imgui.EndGroup();
    return changed;
}

bool CheckboxSetting(BoolSetting& setting, const char* label, display_commander::ui::IImGuiWrapper& imgui) {
    imgui.BeginGroup();
    bool value = setting.GetValue();
    bool changed = imgui.Checkbox(label, &value);
    if (changed) {
        setting.SetValue(value);
    }
    bool current = setting.GetValue();
    bool def = setting.GetDefaultValue();
    if (current != def) {
        imgui.SameLine();
        imgui.PushID(static_cast<int>(reinterpret_cast<uintptr_t>(&setting)));
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%s)", def ? "On" : "Off");
        }
        imgui.PopID();
    }
    imgui.EndGroup();
    return changed;
}

bool CheckboxSetting(OverrideBoolSetting& setting, const char* label, display_commander::ui::IImGuiWrapper& imgui) {
    imgui.BeginGroup();
    bool value = setting.GetValue();
    bool changed = imgui.Checkbox(label, &value);
    if (changed) {
        setting.SetValue(value);
    }
    bool current = setting.GetValue();
    bool def = setting.GetDefaultValue();
    if (current != def) {
        imgui.SameLine();
        imgui.PushID(static_cast<int>(reinterpret_cast<uintptr_t>(&setting)));
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%s)", def ? "On" : "Off");
        }
        imgui.PopID();
    }
    imgui.EndGroup();
    return changed;
}

bool ComboSettingWrapper(ComboSetting& setting, const char* label, display_commander::ui::IImGuiWrapper& imgui,
                         float combo_width) {
    imgui.BeginGroup();
    if (combo_width > 0.f) {
        imgui.SetNextItemWidth(combo_width);
    }
    int value = setting.GetValue();
    const auto& labels = setting.GetLabels();
    int count = static_cast<int>(labels.size());
    bool changed = imgui.Combo(label, &value, labels.data(), count);
    if (changed) {
        setting.SetValue(value);
    }
    int current = setting.GetValue();
    int def = setting.GetDefaultValue();
    if (current != def) {
        const char* def_label = (def >= 0 && def < count) ? labels[static_cast<size_t>(def)] : "Default";
        imgui.SameLine();
        imgui.PushID(static_cast<int>(reinterpret_cast<uintptr_t>(&setting)));
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%s)", def_label);
        }
        imgui.PopID();
    }
    imgui.EndGroup();
    return changed;
}

template <typename EnumType>
bool ComboSettingEnumWrapper(ComboSettingEnum<EnumType>& setting, const char* label,
                             display_commander::ui::IImGuiWrapper& imgui, float combo_width,
                             const ImVec4* label_text_color) {
    imgui.BeginGroup();
    const int stack_id = static_cast<int>(reinterpret_cast<uintptr_t>(&setting));
    if (label_text_color != nullptr) {
        imgui.PushID(stack_id);
    }
    if (combo_width > 0.f) {
        imgui.SetNextItemWidth(combo_width);
    }
    int value = setting.GetValue();
    const auto& labels = setting.GetLabels();
    int count = static_cast<int>(labels.size());
    const char* combo_lbl = (label_text_color != nullptr) ? "##enumcombo" : label;
    bool changed = imgui.Combo(combo_lbl, &value, labels.data(), count);
    if (changed) {
        setting.SetValue(value);
    }
    if (label_text_color != nullptr) {
        imgui.SameLine();
        imgui.TextColored(*label_text_color, "%s", label);
    }
    int current = setting.GetValue();
    int def = setting.GetDefaultValue();
    if (current != def) {
        const char* def_label = (def >= 0 && def < count) ? labels[static_cast<size_t>(def)] : "Default";
        imgui.SameLine();
        imgui.PushID(label_text_color != nullptr ? 1 : stack_id);
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%s)", def_label);
        }
        imgui.PopID();
    }
    if (label_text_color != nullptr) {
        imgui.PopID();
    }
    imgui.EndGroup();
    return changed;
}


template <typename EnumType>
bool RadioSettingEnumWrapper(ComboSettingEnum<EnumType>& setting, const char* group_label,
                             const char* group_tooltip, display_commander::ui::IImGuiWrapper& imgui,
                             RadioSettingLayout layout) {
    imgui.BeginGroup();
    const int stack_id = static_cast<int>(reinterpret_cast<uintptr_t>(&setting));
    imgui.PushID(stack_id);
    bool changed = false;
    if (group_label != nullptr && group_label[0] != '\0') {
        imgui.TextUnformatted(group_label);
        if (group_tooltip != nullptr && imgui.IsItemHovered()) {
            imgui.SetTooltipEx("%s", group_tooltip);
        }
    }
    int v = setting.GetValue();
    const auto& labels = setting.GetLabels();
    const int count = static_cast<int>(labels.size());
    for (int i = 0; i < count; ++i) {
        imgui.PushID(i);
        if (layout == RadioSettingLayout::Horizontal && i > 0) {
            imgui.SameLine(0.f, imgui.GetStyleItemSpacingX());
        }
        if (imgui.RadioButton(labels[static_cast<size_t>(i)], &v, i)) {
            changed = true;
        }
        imgui.PopID();
    }
    if (v != setting.GetValue()) {
        setting.SetValue(v);
        changed = true;
    }
    const int current = setting.GetValue();
    const int def = setting.GetDefaultValue();
    if (current != def) {
        const char* def_label = (def >= 0 && def < count) ? labels[static_cast<size_t>(def)] : "Default";
        imgui.SameLine();
        imgui.PushID(count);
        const float reset_ext = ResetToDefaultButtonExtent(imgui);
        if (imgui.Button(reinterpret_cast<const char*>(ICON_FK_UNDO), ImVec2(reset_ext, reset_ext))) {
            setting.SetValue(def);
            changed = true;
        }
        if (imgui.IsItemHovered()) {
            imgui.SetTooltipEx("Reset to default (%s)", def_label);
        }
        imgui.PopID();
    }
    imgui.PopID();
    imgui.EndGroup();
    return changed;
}

// Explicit template instantiations for ComboSettingEnum and ComboSettingEnumWrapper
template class ComboSettingEnum<ScreensaverMode>;
template bool ComboSettingEnumWrapper<ScreensaverMode>(ComboSettingEnum<ScreensaverMode>&, const char*,
                                                       display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template class ComboSettingEnum<OnPresentReflexMode>;
template bool ComboSettingEnumWrapper<OnPresentReflexMode>(ComboSettingEnum<OnPresentReflexMode>&, const char*,
                                                           display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template class ComboSettingEnum<WindowMode>;
template bool ComboSettingEnumWrapper<WindowMode>(ComboSettingEnum<WindowMode>&, const char*,
                                                  display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template class ComboSettingEnum<InputBlockingMode>;
template bool ComboSettingEnumWrapper<InputBlockingMode>(ComboSettingEnum<InputBlockingMode>&, const char*,
                                                         display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template class ComboSettingEnum<LogLevel>;
template bool ComboSettingEnumWrapper<LogLevel>(ComboSettingEnum<LogLevel>&, const char*,
                                                display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template class ComboSettingEnum<FpsLimiterPreset>;
template bool ComboSettingEnumWrapper<FpsLimiterPreset>(ComboSettingEnum<FpsLimiterPreset>&, const char*,
                                                        display_commander::ui::IImGuiWrapper&, float, const ImVec4*);

template class ComboSettingEnum<modules::display_controls::HdrMode>;

template class ComboSettingEnum<OverlayLabelMode>;
template bool ComboSettingEnumWrapper<OverlayLabelMode>(ComboSettingEnum<OverlayLabelMode>&, const char*,
                                                        display_commander::ui::IImGuiWrapper&, float, const ImVec4*);
template bool RadioSettingEnumWrapper<OverlayLabelMode>(ComboSettingEnum<OverlayLabelMode>&, const char*, const char*,
                                                        display_commander::ui::IImGuiWrapper&, RadioSettingLayout);
template bool RadioSettingEnumWrapper<ScreensaverMode>(ComboSettingEnum<ScreensaverMode>&, const char*, const char*,
                                                       display_commander::ui::IImGuiWrapper&, RadioSettingLayout);

// Smart logging function that only logs settings changed from default values
void LoadTabSettingsWithSmartLogging(const std::vector<SettingBase*>& settings, const std::string& tab_name) {
    std::vector<std::string> changed_settings;

    for (auto* setting : settings) {
        if (setting != nullptr) {
            // Store the original value before loading
            std::string original_value = setting->GetValueAsString();
            setting->Load();
            std::string loaded_value = setting->GetValueAsString();

            // Check if the value changed from default
            if (original_value != loaded_value) {
                changed_settings.push_back(setting->GetKey() + " " + original_value + "->" + loaded_value);
            }
        }
    }

    // Log only if there are changed settings
    if (!changed_settings.empty()) {
        LogInfo("%s settings loaded - %zu non-default values:", tab_name.c_str(), changed_settings.size());
        for (const auto& setting : changed_settings) {
            LogInfo("  %s", setting.c_str());
        }
    } else {
        LogInfo("%s settings loaded - all values at default", tab_name.c_str());
    }
}

// FixedIntArraySetting implementation
FixedIntArraySetting::FixedIntArraySetting(const std::string& key, size_t array_size, int default_value, int min,
                                           int max, const std::string& section)
    : SettingBase(key, section), array_size_(array_size), default_value_(default_value), min_(min), max_(max) {
    // Initialize the atomic array with default values
    values_.resize(array_size_);
    for (size_t i = 0; i < array_size_; ++i) {
        values_[i] = new std::atomic<int>(default_value_);
    }
}

FixedIntArraySetting::~FixedIntArraySetting() {
    // Clean up allocated atomic values
    for (auto* ptr : values_) {
        delete ptr;
    }
}

void FixedIntArraySetting::Load() {
    // Load each array element from ReShade config
    for (size_t i = 0; i < array_size_; ++i) {
        std::string element_key = key_ + "_" + std::to_string(i);
        int value = default_value_;

        if (display_commander::config::get_config_value(section_.c_str(), element_key.c_str(), value)) {
            // Clamp value to min/max range
            value = std::max(min_, std::min(max_, value));
            values_[i]->store(value);
            LogInfo("FixedIntArraySetting::Load() - Loaded %s[%zu] = %d from config", key_.c_str(), i, value);
        } else {
            values_[i]->store(default_value_);
            LogInfo("FixedIntArraySetting::Load() - No config found for %s[%zu], using default %d", key_.c_str(), i,
                    default_value_);
        }
    }
    is_dirty_ = false;
}

void FixedIntArraySetting::Save() {
    if (!is_dirty_) return;

    // Save each array element to ReShade config
    for (size_t i = 0; i < array_size_; ++i) {
        std::string element_key = key_ + "_" + std::to_string(i);
        int value = values_[i]->load();
        display_commander::config::set_config_value(section_.c_str(), element_key.c_str(), value);
        LogInfo("FixedIntArraySetting::Save() - Saved %s[%zu] = %d to config", key_.c_str(), i, value);
    }
    is_dirty_ = false;
}

std::string FixedIntArraySetting::GetValueAsString() const {
    std::string result = "[";
    for (size_t i = 0; i < array_size_; ++i) {
        if (i > 0) result += ",";
        result += std::to_string(values_[i]->load());
    }
    result += "]";
    return result;
}

int FixedIntArraySetting::GetValue(size_t index) const {
    if (index >= array_size_) {
        return default_value_;
    }
    return values_[index]->load();
}

void FixedIntArraySetting::SetValue(size_t index, int value) {
    if (index >= array_size_) return;

    // Clamp value to min/max range
    value = std::max(min_, std::min(max_, value));
    values_[index]->store(value);
    is_dirty_ = true;
    Save();  // Auto-save when value changes
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_ + "["
                         + std::to_string(index) + "]";
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

std::vector<int> FixedIntArraySetting::GetAllValues() const {
    std::vector<int> result;
    result.reserve(array_size_);
    for (size_t i = 0; i < array_size_; ++i) {
        result.push_back(values_[i]->load());
    }
    return result;
}

void FixedIntArraySetting::SetAllValues(const std::vector<int>& values) {
    size_t copy_size = std::min(values.size(), array_size_);
    for (size_t i = 0; i < copy_size; ++i) {
        int value = std::max(min_, std::min(max_, values[i]));
        values_[i]->store(value);
    }
    is_dirty_ = true;
    Save();  // Auto-save when value changes, consistent with other setting types
}

// StringSetting implementation
StringSetting::StringSetting(const std::string& key, const std::string& default_value, const std::string& section)
    : SettingBase(key, section), value_(default_value), default_value_(default_value) {}

void StringSetting::Load() {
    char buffer[256] = {0};
    size_t buffer_size = sizeof(buffer);
    const bool found =
        display_commander::config::get_config_value(section_.c_str(), key_.c_str(), buffer, &buffer_size);
    ::utils::SRWLockExclusive lock(lock_);
    value_ = found ? buffer : default_value_;
    is_dirty_ = false;
}

void StringSetting::Save() {
    if (is_dirty_) {
        display_commander::config::set_config_value(section_.c_str(), key_.c_str(), GetValue());
        is_dirty_ = false;
    }
}

std::string StringSetting::GetValue() const {
    ::utils::SRWLockShared lock(lock_);
    return value_;
}

std::string StringSetting::GetValueAsString() const { return GetValue(); }

void StringSetting::SetValue(const std::string& value) {
    {
        ::utils::SRWLockExclusive lock(lock_);
        if (value_ == value) return;
        value_ = value;
    }
    is_dirty_ = true;
    Save();  // Auto-save when value changes, consistent with other setting types
    std::string reason = "setting changed: " + (section_ != DEFAULT_SECTION ? section_ + "." : "") + key_;
    display_commander::config::save_config(reason.c_str());  // Write to disk
}

}  // namespace ui::new_ui
