#ifndef SCENE_OBJECT_H
#define SCENE_OBJECT_H

#include "TransformNode.h"
#include "TriMesh.h"
#include "MeshPainter.h"
#include "Camera.h"
#include <string>
#include <glm/glm.hpp>

class SceneObject : public TransformNode {
public:
    SceneObject();
    SceneObject(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale);
    virtual ~SceneObject();

    // 渲染相关属性
    void setTriMesh(TriMesh* triMesh) { this->triMesh = triMesh; }
    TriMesh* getTriMesh() const { return triMesh; }

    void setTexturePath(const std::string& path) { this->texturePath = path; }
    const std::string& getTexturePath() const { return texturePath; }

    void setTextureID(unsigned int textureID) { this->textureID = textureID; }
    unsigned int getTextureID() const { return textureID; }

    // 渲染方法
    virtual void render(MeshPainter* painter, Light* light, Camera* camera);
    virtual void render(MeshPainter* painter, Light* light, Camera* camera, const glm::mat4& lightSpaceMatrix);
    virtual void renderForDepth(MeshPainter* painter, const glm::mat4& lightSpaceMatrix);

    // 更新方法
    virtual void update(float deltaTime);

protected:
    TriMesh* triMesh;
    std::string texturePath;
    unsigned int textureID;
};

#endif // SCENE_OBJECT_H