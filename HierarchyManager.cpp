#include "include/HierarchyManager.h"
#include <memory>

HierarchyManager::HierarchyManager() {
}

HierarchyManager::~HierarchyManager() {
    rootObjects.clear();
    root.reset();
}

void HierarchyManager::setRoot(std::shared_ptr<SceneObject> root) {
    this->root = root;
}

void HierarchyManager::addRootObject(std::shared_ptr<SceneObject> object) {
    rootObjects.push_back(object);
}

void HierarchyManager::update(float deltaTime) {
    // 更新根级对象
    for (auto& obj : rootObjects) {
        obj->update(deltaTime);
    }
}

void HierarchyManager::render() {
    // 这个方法现在只是占位符，因为我们需要传递painter, light, camera
    // 实际渲染将在render(painter, light, camera)方法中进行
}

void HierarchyManager::render(MeshPainter* painter, Light* light, Camera* camera) {
    // 渲染根级对象及其子层级
    for (auto& obj : rootObjects) {
        obj->render(painter, light, camera);
    }
}

void HierarchyManager::render(MeshPainter* painter, Light* light, Camera* camera, const glm::mat4& lightSpaceMatrix) {
    // 渲染根级对象及其子层级，带阴影计算
    for (auto& obj : rootObjects) {
        obj->render(painter, light, camera, lightSpaceMatrix);
    }
}

void HierarchyManager::renderForDepth(MeshPainter* painter, const glm::mat4& lightSpaceMatrix) {
    // 渲染根级对象及其子层级用于生成深度图
    for (auto& obj : rootObjects) {
        obj->renderForDepth(painter, lightSpaceMatrix);
    }
}