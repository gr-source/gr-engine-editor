#include "view/projectMenu.hpp"

#include "event/applicationEvent.hpp"

#include "imgui.h"
#include "manager/projectManager.hpp"

#include <gr-base/managers/eventManager.hpp>

#include <gr-base/core/console.hpp>
#include <gr-base/core/scene.hpp>

#include <gr-base/file/file.hpp>

#include <iostream>

extern "C"
{
#include <gr-ini/config.h>
}

#define GET_FLAG_NAME(n) #n

bool ProjectMenu::Load(ProjectInfo *info, const std::string& path)
{
    auto config = config_create();
    if (config == nullptr)
        return false;

    bool result =
        false;

    if (config_load(config, path.c_str()) != 0)
    {
        auto section = config_find_section(config, "project");
        if (section != nullptr)
        {
            auto name = config_get_string(section, "name");
            auto path = config_get_string(section, "path");
            auto version = config_get_string(section, "version");

            info->name = name;
            info->path = path;
            info->version = version;

            result = true;
        }
    }
    config_release(config);

    return result;
}

ProjectMenu::ProjectMenu() : popup_flags(0), m_mainViewport(nullptr), m_style(nullptr), m_io(nullptr)
{
    m_mainViewport = ImGui::GetMainViewport();

    m_style = &ImGui::GetStyle();

    m_io = &ImGui::GetIO();

    try
    {
        m_projects =
            ProjectManager::GetInstance().list();
    } catch (const std::exception& e)
    {}
}

ProjectMenu::~ProjectMenu()
{
    // DebugDraw::Shutdown();
}

void ProjectMenu::Draw()
{
    create_window_project_list();

    switch (popup_flags)
    {
        case ProjectMenuPopup_CreateProject:
            ImGui::OpenPopup(GET_FLAG_NAME(ProjectMenuPopup_CreateProject));
            break;
        default:
            break;
    }

    popup_create_new_project();

    popup_flags = 0;
}

// ********** private ********** //
void ProjectMenu::create_window_project_list()
{
    ImGui::SetNextWindowPos(ImVec2{0.0f, 0.0f}, ImGuiCond_Always);
    ImGui::SetNextWindowSize(m_mainViewport->Size, ImGuiCond_Always);
    if (ImGui::Begin("##create_window_project_list", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar))
        render_project_list();

    ImGui::End();
}

void ProjectMenu::render_project_list()
{
    const ImVec2 avail =
        ImGui::GetContentRegionAvail();

    if (ImGui::Button("Create New Project", ImVec2{avail.x, 0.0f}))
        popup_flags |= ProjectMenuPopup_CreateProject;

    for (auto &project : m_projects)
    {
        if (ImGui::Selectable(project.name.c_str()))
            onProjectSelected(project);
    }
}

void ProjectMenu::popup_create_new_project()
{
    const ImVec2 window_popup_size =
        { 300.0f, 400.0f };

    const ImVec2 window_popup_pos =
        (m_mainViewport->Size / 2.0f) - (window_popup_size / 2.0f);

    ImGui::SetNextWindowSize(window_popup_size, ImGuiCond_Always);
    ImGui::SetNextWindowPos(window_popup_pos, ImGuiCond_Always);

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse |
        ImGuiWindowFlags_AlwaysAutoResize;

    const bool isOpen =
        ImGui::BeginPopupModal(GET_FLAG_NAME(ProjectMenuPopup_CreateProject), nullptr, flags);
    if (!isOpen)
        return;

    ImGui::SeparatorText("Create Project");

    ImGui::NewLine();

    ImGui::Text("Name: ");
    // ImGui::N();
    
    if (!ImGui::IsAnyItemActive() && !ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        ImGui::SetKeyboardFocusHere(0);

    static char name[64] = "MyFirstProject";

    ImGui::InputText("##create_project_input_name", name, 64);

    ImGui::NewLine();

    auto avail = ImGui::GetContentRegionAvail();
    
    if (ImGui::Button("Create", ImVec2{avail.x, 0.0f}))
    {
        ProjectDesc desc;
        desc.name = name;
        desc.version = "0.1.0";

        ProjectInfo info;
        if (ProjectManager::GetInstance().create(desc, &info))
            m_projects.push_back(info);

        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
}


void ProjectMenu::onProjectSelected(const ProjectInfo& info)
{
    if (!ProjectManager::GetInstance().open(info.path))
    {
        std::cout << "[!] Fail in to open project: " << info.path << std::endl;
        return;
    }

    EventManager::EmitAsync<ApplicationEvent_SetWorkspace>(
    {
        .id = WorkspaceID_Editor
    });
}

// uninstall engine
// rm -rf ~/.cache/gr-engine ~/.config/gr-engine ~/.local/share/gr-engine
