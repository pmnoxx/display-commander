// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "feedback.hpp"

#ifdef DC_FEEDBACK_END

// Source Code <Display Commander>
#include "../../config/global_overrides_file.hpp"
#include "../../utils/logging.hpp"
#include "../../utils/string_utils.hpp"
#include "../../version.hpp"
#include "../ui_colors.hpp"
#include "main_new_tab.hpp"

// Libraries <ReShade> / <imgui>
#include <imgui.h>

// Libraries <standard C++>
#include <atomic>
#include <cstdint>
#include <ctime>
#include <iterator>
#include <random>
#include <string>
#include <thread>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows>
#include <shellapi.h>
#include <winhttp.h>

namespace ui::new_ui {
namespace {

// The Google Form that collects the answers. It refuses texts that are not exactly the same as in the form.
constexpr const char* kFormPath = "/forms/d/e/1FAIpQLSdtAyc6SMqTmcDm_KnOGycZ40BxX42KpjHLT3Z2Pg1N1_guFA/";
constexpr const char* kEntryParts = "entry.384919391";
constexpr const char* kEntryComment = "entry.1988213527";
constexpr const char* kEntryVersion = "entry.1276716627";
constexpr const char* kEntryId = "entry.1942433949";
constexpr const char* kEntrySystem = "entry.1380681946";
constexpr const char* kParts[] = {
    "FPS limiter",
    "Display settings (resolution, HDR)",
    "Window mode",
    "VSync / tearing",
    "OSD",
    "Running in the background",
    "DLSS settings",
    "Input blocking",
    "Audio",
    "Keyboard hotkeys",
    "ReShade tab",
    "Controller: stick settings",
    "Controller: button remapping",
    "Controller: autofire",
    "Controller: Home button shortcuts",
};

struct Question {
    const char* entry;
    const char* text;
    int options;  // the first ones of kOptions
};
constexpr const char* kOptions[] = {"Yes", "No", "I don't mind"};
constexpr Question kQuestions[] = {
    {"entry.1467046492", "Do you use a controller in your games?", 2},
    {"entry.1274275506", "Should the Controller tab be removed?", 3},
    {"entry.483330811", "Should the ReShade tab be removed?", 3},
    {"entry.1528965243", "Do you want to try Display Commander 2.0 with the new FPS limiter?", 2},
};
int g_choices[std::size(kQuestions)] = {-1, -1, -1, -1};

// Kept for all games in global_overrides.toml once the answers are sent: everyone is asked, and counts, once. 0: does not
// want to answer.
constexpr const char* kIdKey = "Feedback.Id";
// Also for all games.
constexpr const char* kClosedKey = "Feedback.Closed";

enum class SendState { kNone, kSending, kSent, kFailed };
std::atomic<SendState> g_state{SendState::kNone};
std::atomic<ULONGLONG> g_sent_ms{0};

bool PostAnswers(const std::string& answers) {
    const HINTERNET session = WinHttpOpen(L"DisplayCommander/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                          WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    const HINTERNET connection =
        session != nullptr ? WinHttpConnect(session, L"docs.google.com", INTERNET_DEFAULT_HTTPS_PORT, 0) : nullptr;
    const std::wstring path = display_commander::utils::Utf8ToWide(std::string(kFormPath) + "formResponse");
    const HINTERNET request =
        connection != nullptr ? WinHttpOpenRequest(connection, L"POST", path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                                   WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
                              : nullptr;
    DWORD status = 0;
    if (request != nullptr) {
        // A form that wants a login redirects to it, which would end in "200 OK" too.
        DWORD disable = WINHTTP_DISABLE_REDIRECTS;
        WinHttpSetOption(request, WINHTTP_OPTION_DISABLE_FEATURE, &disable, sizeof(disable));
        WinHttpSetTimeouts(request, 10000, 10000, 10000, 10000);
        const DWORD size = static_cast<DWORD>(answers.size());
        DWORD status_size = sizeof(status);
        if (!WinHttpSendRequest(request, L"Content-Type: application/x-www-form-urlencoded", static_cast<DWORD>(-1),
                                const_cast<char*>(answers.data()), size, size, 0)
            || !WinHttpReceiveResponse(request, nullptr)
            || !WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                    WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_size, WINHTTP_NO_HEADER_INDEX)) {
            LogWarn("Feedback: sending failed, error %lu", GetLastError());
        }
    }
    if (request != nullptr) WinHttpCloseHandle(request);
    if (connection != nullptr) WinHttpCloseHandle(connection);
    if (session != nullptr) WinHttpCloseHandle(session);
    LogInfo("Feedback: the form answered with status %lu", status);
    return status == 200;
}

void DrawQuestion(display_commander::ui::IImGuiWrapper& imgui, size_t index) {
    imgui.Text("%s", kQuestions[index].text);
    for (int i = 0; i < kQuestions[index].options; ++i) {
        imgui.SameLine();
        imgui.RadioButton((std::string(kOptions[i]) + "##feedback" + std::to_string(index)).c_str(), &g_choices[index],
                          i);
    }
}

}  // namespace

void DrawFeedbackSection(display_commander::ui::IImGuiWrapper& imgui) {
    if (std::time(nullptr) >= DC_FEEDBACK_END) return;  // the form is closed
    static std::string id;
    static bool hidden = display_commander::config::GetGlobalOverrideValue(kIdKey, id);
    if (hidden) return;
    const SendState state = g_state.load();
    if (state == SendState::kSent && GetTickCount64() - g_sent_ms.load() > 10000) return;
    static char comment[500] = {};
    static bool used[std::size(kParts)] = {};
    static bool send_system = false;
    static std::string answers;

    // Green to stand out: yellow and red already mean warning and experimental.
    ui::colors::PushCollapsingHeaderColors(&imgui, ImVec4(0.10f, 0.36f, 0.17f, 1.0f), ImVec4(0.13f, 0.44f, 0.21f, 1.0f),
                                           ImVec4(0.15f, 0.50f, 0.24f, 1.0f), ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    static bool closed = [] {
        std::string value;
        return display_commander::config::GetGlobalOverrideValue(kClosedKey, value) && value == "1";
    }();
    const bool open = imgui.CollapsingHeader("Feedback", closed ? 0 : ImGuiTreeNodeFlags_DefaultOpen);
    if (imgui.IsItemToggledOpen()) {
        closed = !open;
        display_commander::config::SetGlobalOverrideValue(kClosedKey, closed ? "1" : "0");
    }
    ui::colors::PopCollapsingHeaderColors(&imgui);
    if (!open) return;

    imgui.Indent();
    if (state == SendState::kSent) {
        imgui.TextColored(ui::colors::TEXT_SUCCESS, "Thank you! This section disappears now, in all games.");
        imgui.Unindent();
        return;
    }
    imgui.TextWrapped(
        "Which parts of Display Commander should stay? Parts that nobody uses may be removed. Until January 14, 2027.");
    imgui.Spacing();

    DrawQuestion(imgui, 0);
    imgui.Text("Which of these do you use?");
    imgui.Indent();
    imgui.Columns(2, "feedback_parts", false);
    for (size_t i = 0; i < std::size(kParts); ++i) {
        imgui.Checkbox((std::string(kParts[i]) + "##feedback").c_str(), &used[i]);
        imgui.NextColumn();
    }
    imgui.Columns(1);
    imgui.Unindent();

    for (size_t i = 1; i < std::size(kQuestions); ++i) DrawQuestion(imgui, i);
    imgui.Text("Seen bugs, or any wishes? (optional)");
    imgui.SetNextItemWidth(imgui.GetContentRegionAvail().x);
    imgui.InputText("##feedback_comment", comment, sizeof(comment));

    static const std::string system = GetSystemSummary();
    imgui.Checkbox("Also send my game and system:##feedback", &send_system);
    imgui.Indent();
    imgui.TextWrapped("%s", system.c_str());
    imgui.Unindent();

    const bool can_send = g_choices[0] >= 0 && state != SendState::kSending;
    if (!can_send) imgui.BeginDisabled();
    if (imgui.Button("Send feedback")) {
        if (id.empty()) {
            std::random_device random;
            // 62 random bits: a TOML number has at most 63.
            id = std::to_string((static_cast<uint64_t>(random() >> 2) << 32) | random());
        }
        using display_commander::utils::UrlEncode;
        answers = std::string(kEntryVersion) + "=" + UrlEncode(DISPLAY_COMMANDER_VERSION_STRING);
        for (size_t i = 0; i < std::size(kQuestions); ++i) {
            if (g_choices[i] >= 0) answers += std::string("&") + kQuestions[i].entry + "=" + UrlEncode(kOptions[g_choices[i]]);
        }
        for (size_t i = 0; i < std::size(kParts); ++i) {
            if (used[i]) answers += std::string("&") + kEntryParts + "=" + UrlEncode(kParts[i]);
        }
        if (comment[0] != '\0') answers += std::string("&") + kEntryComment + "=" + UrlEncode(comment);
        answers += std::string("&") + kEntryId + "=" + id;
        if (send_system) answers += std::string("&") + kEntrySystem + "=" + UrlEncode(system);
        g_state.store(SendState::kSending);
        std::thread([body = answers, sent_id = id]() {
            const bool sent = PostAnswers(body);
            if (sent) display_commander::config::SetGlobalOverrideValue(kIdKey, sent_id);
            g_sent_ms.store(GetTickCount64());
            g_state.store(sent ? SendState::kSent : SendState::kFailed);
        }).detach();
    }
    if (!can_send) imgui.EndDisabled();
    imgui.SameLine();
    if (imgui.Button("No thanks, hide this")) {
        hidden = true;
        display_commander::config::SetGlobalOverrideValue(kIdKey, "0");
    }
    if (imgui.IsItemHovered()) imgui.SetTooltip("Hides this section in all games. Nothing is sent.");

    if (state == SendState::kSending) {
        imgui.SameLine();
        imgui.Text("Sending...");
    } else if (state == SendState::kFailed) {
        imgui.SameLine();
        imgui.TextColored(ui::colors::TEXT_WARNING, "Could not send it.");
        imgui.SameLine();
        if (imgui.Button("Open the form in the browser")) {
            const std::string url =
                std::string("https://docs.google.com") + kFormPath + "viewform?usp=pp_url&" + answers;
            ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOW);
            display_commander::config::SetGlobalOverrideValue(kIdKey, id);
        }
    }
    imgui.TextWrapped(
        "Sends only what you enter here, the version of Display Commander and a random number, so that everyone counts "
        "once. It goes to a Google Form, and only when you press the button. Nobody can answer you there: to get help "
        "with a bug, use \"Report issue\" in the Support section of the Main tab.");
    imgui.Unindent();
}

}  // namespace ui::new_ui

#endif  // DC_FEEDBACK_END
