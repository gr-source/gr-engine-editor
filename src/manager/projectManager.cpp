#include "manager/projectManager.hpp"

#include <gr-base/file/file.hpp>

#include <filesystem>
#include <stdexcept>
#include <cstring>
#include <array>

extern "C"
{
#include <gr-ini/config.h>
}

static const std::array<const std::string, 8> m_assetsFile {
    "animation",
    "material",
    "texture",
    "shader",
    "script",
    "mesh",
    "scene",
    "model",
};

// public
ProjectManager& ProjectManager::GetInstance()
{
    static ProjectManager gProjectManager;
    return gProjectManager;
}

std::vector<ProjectInfo> ProjectManager::list() const
{
    auto dir = gfile::get_home_directory() + "/gr-engine";
    if (!gfile::exists(dir))
        throw std::runtime_error(strerror(ENOTDIR));

    std::vector<ProjectInfo> projectList;

    for (auto &entry : std::filesystem::directory_iterator(dir))
    {
        if (!entry.is_directory() || !gfile::exists(entry.path() / "metadata.ini"))
            continue;

        auto config = config_create();
        if (config == nullptr)
            continue;

        config_load(config, (entry.path() / "metadata.ini").c_str());
        {
            auto section = config_find_section(config, "project");
            if (section != nullptr)
            {
                auto name = config_get_string(section, "name");
                // auto path = config_get_string(section, "path");
                auto version = config_get_string(section, "version");

                ProjectInfo info;
                info.name = name;
                info.path = entry.path();
                info.version = version;

                projectList.push_back(info);
            }
        }
        config_release(config);
    }

    return projectList;
}

bool ProjectManager::open(const std::string& dir)
{
    std::string metadata =
        dir + "/metadata.ini";

    if (!gfile::exists(metadata))
        return false;

    auto config = config_create();
    if (config == nullptr)
        return false;

    m_project = nullptr;

    if (config_load(config, metadata.c_str()) == CONFIG_TRUE)
    {
        auto section = config_find_section(config, "project");
        if (section != nullptr)
        {
            auto name = config_get_string(section, "name");
            // auto path = config_get_string(section, "path");
            auto version = config_get_string(section, "version");

            m_project = std::make_unique<ProjectInfo>();
            m_project->name = name;
            m_project->path = dir;
            m_project->version = version;
        }
    }
    config_release(config);

    return isOpen();
}


bool ProjectManager::create(const ProjectDesc& desc, ProjectInfo* info)
{
    const std::string path =
        gfile::get_home_directory() + "/gr-engine/" + desc.name;

    if (gfile::exists(path))
        return false;
    
    if (!gfile::create_directory(path))
        return false;

    auto config = config_create();
    if (config == nullptr)
    {
        gfile::remove(path);

        return false;
    }

    auto section = config_create_section(config, "project");
    config_set_string(section, "name", desc.name.c_str());
    config_set_string(section, "path", path.c_str());
    config_set_string(section, "version", desc.version.c_str());

    config_save(config, (path + "/metadata.ini").c_str());

    config_release(config);

    if (!gfile::exists(path + "/assets"))
        gfile::create_directory(path + "/assets");

    for (auto &dir : m_assetsFile)
    {
        auto fullPath = path + "/assets/" + dir;

        if (!gfile::exists(fullPath))
            gfile::create_directory(fullPath);
    }

    info->name = desc.name;
    info->path = path;
    info->version = desc.version;

    return true;
}

void ProjectManager::close()
{
    m_project = nullptr;
}

bool ProjectManager::isOpen() const
{
    return m_project != nullptr;
}

ProjectInfo* ProjectManager::getCurrent() const
{
    return isOpen() ? m_project.get() : nullptr;
}


