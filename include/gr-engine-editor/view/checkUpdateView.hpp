#pragma once

#include "view/iwindowView.hpp"

#include "imgui.h"

#include <vector>
#include <string>

class CheckUpdateView : public IWindowView
{
public:
    CheckUpdateView();

    void sendMessage(const std::string& msg);

    void taskFinished();

private:
    std::vector<std::string> m_messages;

    ImVec2 m_window_size;

    void Draw() override;
};



