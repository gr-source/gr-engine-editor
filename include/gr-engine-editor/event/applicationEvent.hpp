#pragma once

#include "gr-base/core/ievent.hpp"

#include <cstdint>
#include <string>

typedef uint32_t WorkspaceID;

enum WorkspaceID_
{
    WorkspaceID_Main = 0,
    WorkspaceID_Editor = 1
};

struct ApplicationEvent_SetWorkspace : IEvent
{
    WorkspaceID id = 0;
};



