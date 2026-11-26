#include "view/workspace/mainWorkspace.hpp"

#include "event/mainWorkspaceEvent.hpp"
#include "event/editorApplicationEvent.hpp"

#include <gr-base/managers/eventManager.hpp>

#include <gr-base/file/file.hpp>
#include <iostream>

extern "C"
{
#include <gr-ini/config.h>
}

#include "view/checkUpdateView.hpp"
#include "view/projectMenu.hpp"

// #include "imgui.h"

MainWorkspace::MainWorkspace()
{
    EventManager::Subscribe<MainWorkspace_onPostCheckUpdate>(&MainWorkspace::onPostCheckUpdate, this);
}

void MainWorkspace::DrawWorkspace()
{
    viewManager.renderer();
}

// private
void MainWorkspace::Initialize()
{
    viewManager.add<CheckUpdateView>()->open = true;
    viewManager.add<ProjectMenu>()->open = true;
}

void MainWorkspace::onPostCheckUpdate(MainWorkspace_onPostCheckUpdate& event)
{
    viewManager.hide<CheckUpdateView>();

    auto config = config_create();
    if (config != NULL)
    {
        std::string configFile = gfile::get_config_directory() + "/config.ini";
        if (config_load(config, configFile.c_str()) == CONFIG_TRUE)
        {
            gSection* section = config_find_section(config, "project");
            if (section != NULL)
            {
                const char* path = config_get_string(section, "path");
                if (path != NULL && gfile::exists(path))
                {
                    EventManager::EmitAsync<EditorApplicationEvent_onOpenProject>({
                            .absoluteDir = path
                        });
                }
            }
        }
    }

    config_release(config);
}

