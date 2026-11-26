#pragma once

#include "core/projectInfo.hpp"

#include <memory>
#include <vector>

struct ProjectDesc
{
    std::string name;
    std::string version;
};

class ProjectManager
{
public:
    static ProjectManager& GetInstance();

    std::vector<ProjectInfo> list() const;

    bool open(const std::string& dir);

    bool create(const ProjectDesc& desc, ProjectInfo* info);

    void close();

    bool isOpen() const;

    ProjectInfo* getCurrent() const;

private:
    std::unique_ptr<ProjectInfo> m_project;
};


