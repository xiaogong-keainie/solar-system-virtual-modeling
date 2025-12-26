#ifndef HIERARCHY_MANAGER_H
#define HIERARCHY_MANAGER_H

#include "SceneObject.h"
#include "MeshPainter.h"
#include "Camera.h"
#include <vector>
#include <memory>

class HierarchyManager {
public:
    HierarchyManager();
    ~HierarchyManager();

    // 设置根节点
    void setRoot(std::shared_ptr<SceneObject> root);
    std::shared_ptr<SceneObject> getRoot() const { return root; }

    // 添加根级对象
    void addRootObject(std::shared_ptr<SceneObject> object);

    // 更新整个层级结构
    void update(float deltaTime);

    // 渲染整个层级结构
    void render();
    void render(MeshPainter* painter, Light* light, Camera* camera);
    void render(MeshPainter* painter, Light* light, Camera* camera, const glm::mat4& lightSpaceMatrix);
    void renderForDepth(MeshPainter* painter, const glm::mat4& lightSpaceMatrix);

    // 获取所有对象（用于管理）
    const std::vector<std::shared_ptr<SceneObject>>& getRootObjects() const { return rootObjects; }

private:
    std::shared_ptr<SceneObject> root;
    std::vector<std::shared_ptr<SceneObject>> rootObjects;
};

#endif // HIERARCHY_MANAGER_H