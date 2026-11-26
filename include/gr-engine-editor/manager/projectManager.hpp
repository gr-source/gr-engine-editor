#pragma once

#include "core/projectInfo.hpp"

#include <memory>

class ProjectManager
{
public:
    static ProjectManager& GetInstance();

    bool Open(const std::string& file);

    void Close();

    bool Has() const;

    ProjectInfo* GetCurrent() const;

private:
    std::unique_ptr<ProjectInfo> m_project;
};


