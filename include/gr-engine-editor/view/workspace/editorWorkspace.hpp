#pragma once

// #include <climits>
#include <cstdint>
// #include <filesystem>

#include <functional>
#include <gr-base/core/gameObject.hpp>
#include <gr-base/core/console.hpp>

#include "gr-base/core/geometry/default.hpp"
// #include "gr-base/core/rendertarget.hpp"
#include "gr-base/core/scene.hpp"
// #include "gr-base/core/thread/asynctask.hpp"

// #include <gr-base/asset/assetPtr.hpp>

#include "Global.h"

// #include "guizmo/ImGuizmo.h"

#include "manager/viewManager.hpp"
// #include "plugin/default.hpp"

#include <gr-render/default.hpp>

#include <gr-base/script/default.hpp>

#include "core/default.hpp"

#include "view/workspace/iworkspace.hpp"

#include "view/editor/editorContext.hpp"

#include <gr-base/ecs/default.hpp>
#include <gr-render/uniformBuffer.hpp>

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

#include <gr-ini/config.h>

#ifdef __cplusplus
}
#endif // __cplusplus

using EditorPopupFlags_ = std::uint32_t;

enum EditorPopupFlags : EditorPopupFlags_
{
    EditorPopupFlags_AddComponent           = 7,
    EditorPopupFlags_RenameGameObject       = 16,
    EditorPopupFlags_SceneAddOption         = 17,
};

#define GET_FLAG_NAME(c) #c

enum class EngineState
{
    Edit,
    Play,
};

typedef struct gtreefile
{
    std::string path;

    gtreefile *parent;

    std::string name;

    std::string extension;

    TextureRef texture;

    bool bdirectory;

    std::vector<gtreefile> children;
} gtreefile;

class EditorWorkspace : public IWorkspace
{
    struct HotReloadPass
    {
        std::unordered_map<Scene*, std::vector<std::tuple<Signature, std::vector<Entity>>>> recreatePerScene;
    };
public:
    EditorWorkspace();
    ~EditorWorkspace() override;

    void Update() override;

    void Render3D() override;

    void RenderUI() override;

    // void onFocus() override;

    // void onBlur() override;

    void dropPath(const std::vector<std::string>& entries) override;

    void loadScript(const std::string& dir);

    HotReloadPass CheckComponentInfo(std::vector<ComponentInfo>& components);

    void ReloadComponentPass(const HotReloadPass& pass);

    void LoadReources();
    
    void SetupTexture(IconType type, TextureRef texture);

    inline ViewManager& GetViewManager()
    {
        return viewManager;
    }

private:
    std::unique_ptr<engine::renderer::UniformBuffer> m_cameraUBO;
    std::unique_ptr<engine::renderer::UniformBuffer> m_lightUBO;
    std::unique_ptr<engine::renderer::UniformBuffer> m_timeUBO;

    std::unordered_map<std::string, std::function<void(GameObject *)>> m_guiscriptmap;

    EngineState m_state;

    ProjectInfo* m_project;

    ImGuiViewport *m_viewport;

    std::vector<std::string> allComponentName;

    uint32_t popupFlags;

    ImGuiIO *mImGuiIO;

    std::vector<Entity> uiEntityList;

    std::vector<Entity> entitiesMarker;

    ViewManager viewManager;

    EditorContext context;

    void Initialize() override;

    void Shutdown() override;

    void initialize();
    void shutdown();

    void drawScene(Scene* scene);

    void create_dock();

    void create_window_hierarchy();

    void create_render_hierarchy(Scene* scene);

    void drop_gameobject(std::function<void (Entity)> func);

    void RenderSceneObject(Scene *scene);

    void ShowGameObjectHierarchy(GameObject& go);

    bool dragDropGameObject(Entity entity, const std::string &name);

    void PopupMenuAdd();

    void create_window_property();

    void create_render_property();

    void create_call_popup();

    void create_popup();

    void create_popup_add_component();

    void create_popup_rename_object();

    void ShowComponentInfoUI(GameObject& go, const ComponentInfo* info);

    void ShowUserComponentUI(void *component);

    void renderDropGameObject(GameObject **ref);

    void OnPropertyTransformLocal(GameObject& go, TransformLocal& transform);

    void OnPropertyCamera(GameObject& go, Camera& camera);
    
    void OnPropertyMeshFilter(GameObject& go, MeshFilter& meshFilter);

    void OnPropertyMeshRender(GameObject& go, MeshRender& meshRender);

    void OnPropertyLight(GameObject& go, Light& light);

    void render_shader_property(const std::string &name, Material *material);

    void RenderShaderUniform(Material *material, gr::shader *shader);

    void dropShaderInMaterial(Material *material);

    void InsertTexture(Material *material);

    template <typename T, typename... Args>
    static void OutputGameObject(GameObject **ref, GameObject *go);

    void loadComponentName();
};


