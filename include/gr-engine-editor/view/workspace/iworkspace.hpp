#pragma once

#include "view/iview.hpp"

#include <vector>
#include <string>

class IWorkspace
{
public:
    IWorkspace();

    virtual ~IWorkspace() {}

    virtual void Initialize() {}

    virtual void Shutdown() {}

    virtual void Update() {}

    virtual void Render3D() {}

    virtual void RenderUI() {}

    virtual void dropPath(const std::vector<std::string>& entries) {}
};


