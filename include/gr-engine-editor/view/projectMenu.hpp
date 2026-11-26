#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <atomic>
#include <array>
#include <memory>

#include "default.hpp"

#include <imgui.h>

#include "core/projectInfo.hpp"

#include "iwindowView.hpp"

typedef uint32_t ProjectMenuPopup;

enum ProjectMenuPopup_
{
    ProjectMenuPopup_CreateProject = 1 << 1,
};

struct ProjectDesc
{
    std::string name;
    std::string version;
};

class ProjectMenu : public IWindowView
{
public:
    static bool Load(ProjectInfo *info, const std::string& path);

    ProjectMenu();
    ~ProjectMenu() override;

    void Draw() override;

private:
    std::vector<ProjectInfo> m_projects;

    ImGuiViewport *m_mainViewport;

    ImGuiStyle *m_style;

    ProjectMenuPopup popup_flags;

    ImGuiIO *m_io;

    void create_window_project_list();

    void render_project_list();

    void popup_create_new_project();

    bool create_project(const ProjectDesc& desc, ProjectInfo* info) const;

    static void CreateProjectAssets(const std::string &path);

    void read_project_directory();

    static bool ReadLastProject();
};


