#include "view/checkUpdateView.hpp"

#include "event/mainWorkspaceEvent.hpp"

#include "gr-base/managers/eventManager.hpp"
#include "gr-base/managers/taskmanager.hpp"

#include "task/checkUpdateTask.hpp"

#include "imgui.h"

CheckUpdateView::CheckUpdateView() : m_window_size{500, 300}
{
    TaskManager::Add<CheckUpdateTask>(this);
}

void CheckUpdateView::sendMessage(const std::string& msg)
{
    m_messages.push_back(msg);
}

void CheckUpdateView::taskFinished()
{
    EventManager::Emit<MainWorkspace_onPostCheckUpdate>({});
}

// private
void CheckUpdateView::Draw()
{
    ImGuiViewport* vp =
        ImGui::GetMainViewport();

    ImGui::SetNextWindowSize(m_window_size, ImGuiCond_Always);
    ImGui::SetNextWindowPos(
        ImVec2(
            vp->Pos.x + (vp->Size.x - m_window_size.x) * 0.5f,
            vp->Pos.y + (vp->Size.y - m_window_size.y) * 0.5f
        ),
        ImGuiCond_Always
    );

    ImGui::Begin("Check Update", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

    const ImVec2 avail = ImGui::GetContentRegionAvail();

    ImGui::SeparatorText("Checking resources...");

    for (auto& msg : m_messages)
        ImGui::Text("File: %s", msg.c_str());

    ImGui::End();
}

