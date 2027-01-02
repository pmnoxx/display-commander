// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#include "report_form.hpp"

// Source Code <Display Commander>
#include "../../utils/logging.hpp"
#include "../../utils/string_utils.hpp"
#include "../../version.hpp"
#include "../ui_colors.hpp"
#include "main_new_tab.hpp"

// Libraries <ReShade> / <imgui>
#include <imgui.h>

// Libraries <standard C++>
#include <atomic>
#include <ctime>
#include <iterator>
#include <string>
#include <thread>

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows>
#include <winhttp.h>

namespace ui::new_ui {
namespace {

constexpr const char* kTopics[] = {"Crash or freeze", "FPS limit", "Display or window", "Mouse, keyboard or controller", "Sound", "Something else"};

enum class SendState { kNone, kSending, kSent, kThanks, kFailed };

struct ReportForm {
    const char* path;
    const char* entry_text;
    const char* entry_topic;  // nullptr: has none
    const char* entry_system;
    const char* entry_version;
    const char* label;
    const char* question;
    char text[2000] = {};
    int topic = -1;
    bool send_system = true;
    std::atomic<SendState> state{SendState::kNone};
};

ReportForm g_bug{"/forms/d/e/1FAIpQLSd8Y8PFLMMS3YzSYAB-_3mmmZJsaKhZw46cL0if9p9A3FRh3Q/",
                 "entry.1954129482", "entry.679927267", "entry.1304393251", "entry.1055235236",
                 "Send a bug report (no account needed)", "What happens, and what did you expect?"};
ReportForm g_idea{"/forms/d/e/1FAIpQLSegds3IcWNgtgYpsBAaA4qF1sU2mofuNfQVs9tuEKhwPjubSw/",
                  "entry.1566510186", nullptr, "entry.447857811", "entry.135137847",
                  "Send a suggestion (no account needed)", "What would you like, and what for?"};

void DrawForm(display_commander::ui::IImGuiWrapper& imgui, ReportForm& form) {
    if (!imgui.TreeNodeEx(form.label, ImGuiTreeNodeFlags_None)) return;
    imgui.PushID(form.label);
    const SendState state = form.state.load();
    imgui.Text("%s", form.question);
    imgui.InputTextMultiline("##text", form.text, sizeof(form.text), ImVec2(imgui.GetContentRegionAvail().x, imgui.GetTextLineHeight() * 5.0f));
    if (form.entry_topic != nullptr) {
        for (int i = 0; i < static_cast<int>(std::size(kTopics)); ++i) {
            if (i % 3 != 0) imgui.SameLine();
            imgui.RadioButton(kTopics[i], &form.topic, i);
        }
    }

    static const std::string system = GetSystemSummary();
    imgui.Checkbox("Also send my game and system:", &form.send_system);
    imgui.Indent();
    imgui.TextWrapped("%s", system.c_str());
    imgui.Unindent();

    const bool can_send = form.text[0] != '\0' && state != SendState::kSending;
    if (!can_send) imgui.BeginDisabled();
    if (imgui.Button("Send")) {
        using display_commander::utils::UrlEncode;
        std::string answers = std::string(form.entry_version) + "=" + UrlEncode(DISPLAY_COMMANDER_VERSION_STRING);
        answers += std::string("&") + form.entry_text + "=" + UrlEncode(form.text);
        if (form.topic >= 0) answers += std::string("&") + form.entry_topic + "=" + UrlEncode(kTopics[form.topic]);
        if (form.send_system) answers += std::string("&") + form.entry_system + "=" + UrlEncode(system);
        form.state.store(SendState::kSending);
        std::thread([&form, answers]() {
            form.state.store(PostToGoogleForm(form.path, answers) ? SendState::kSent : SendState::kFailed);
        }).detach();
    }
    if (!can_send) imgui.EndDisabled();
    if (state == SendState::kSending) {
        imgui.SameLine();
        imgui.Text("Sending...");
    } else if (state == SendState::kSent) {
        form.text[0] = '\0';
        form.topic = -1;
        form.state.store(SendState::kThanks);
    } else if (state == SendState::kThanks) {
        imgui.SameLine();
        imgui.TextColored(ui::colors::TEXT_SUCCESS, "Sent. Thank you!");
    } else if (state == SendState::kFailed) {
        imgui.SameLine();
        imgui.TextColored(ui::colors::TEXT_WARNING, "Could not send it. Your text is still here, please try again later.");
    }
    imgui.TextWrapped(
        "Sends only what you see here and the version of Display Commander to a Google Form, and only when you press the "
        "button. There are no answers, and not everything can be fixed or added.");
    imgui.PopID();
    imgui.TreePop();
}

}  // namespace

bool PostToGoogleForm(const char* form_path, const std::string& answers) {
    const HINTERNET session = WinHttpOpen(L"DisplayCommander/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                          WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    const HINTERNET connection =
        session != nullptr ? WinHttpConnect(session, L"docs.google.com", INTERNET_DEFAULT_HTTPS_PORT, 0) : nullptr;
    const std::wstring path = display_commander::utils::Utf8ToWide(std::string(form_path) + "formResponse");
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
            LogWarn("Google Form: sending failed, error %lu", GetLastError());
        }
    }
    if (request != nullptr) WinHttpCloseHandle(request);
    if (connection != nullptr) WinHttpCloseHandle(connection);
    if (session != nullptr) WinHttpCloseHandle(session);
    LogInfo("Google Form: answered with status %lu", status);
    return status == 200;
}

void DrawReportForms(display_commander::ui::IImGuiWrapper& imgui) {
    if (std::time(nullptr) < DC_BUG_REPORTS_END) {
        DrawForm(imgui, g_bug);
    } else {
        imgui.TextWrapped("This version is older than 2 weeks. Found a bug? Please try the newest version first.");
    }
    DrawForm(imgui, g_idea);
}

}  // namespace ui::new_ui
