# 计算机图形学项目技术文档

## 第一部分：类综述

### 1.1 核心类结构

本项目采用面向对象的设计模式，构建了一个完整的太阳系模拟系统。以下是主要类及其作用：

#### 1.1.1 TransformNode（变换节点类）

- **作用**：提供3D空间变换的基础功能，包括平移、旋转、缩放
- **功能**：
  - 维护局部和全局变换矩阵
  - 实现层级关系（父子节点）
  - 提供变换矩阵的脏标记机制，优化性能
  - 支持欧拉角旋转表示

#### 1.1.2 SceneObject（场景对象类）

- **作用**：继承自TransformNode，封装渲染相关的属性和方法
- **功能**：
  - 管理网格数据（TriMesh）
  - 管理纹理路径和ID
  - 提供渲染接口
  - 支持阴影渲染

#### 1.1.3 CelestialObject（天体对象类）

- **作用**：继承自SceneObject，专门用于表示天体
- **功能**：
  - 实现自转和公转逻辑
  - 管理自转速度、公转速度、轨道半径等参数
  - 支持全局速度和大小控制
  - 维护初始位置信息

#### 1.1.4 HierarchyManager（层级管理器）

- **作用**：管理场景中所有对象的层级关系
- **功能**：
  - 统一管理根级对象
  - 批量更新所有对象的变换
  - 批量渲染整个场景
  - 支持深度渲染模式

#### 1.1.5 TriMesh（网格类）

- **作用**：管理3D几何体数据
- **功能**：
  - 存储顶点位置、颜色、法向量、纹理坐标
  - 支持多种几何体生成（球体、立方体、圆柱体等）
  - 计算法向量
  - 支持模型加载（OFF、OBJ格式）

#### 1.1.6 Light（光源类）

- **作用**：继承自TriMesh，管理光照参数
- **功能**：
  - 管理环境光、漫反射、镜面反射参数
  - 设置衰减系数
  - 计算阴影投影矩阵

#### 1.1.7 Camera（相机类）

- **作用**：管理观察变换和投影变换
- **功能**：
  - 实现球面坐标系的相机控制
  - 支持透视投影和正交投影
  - 处理键盘输入控制相机移动

#### 1.1.8 MeshPainter（网格绘制器）

- **作用**：管理OpenGL渲染对象和着色器程序
- **功能**：
  - 管理VAO、VBO等OpenGL对象
  - 加载和编译着色器
  - 绑定光照和材质参数
  - 执行实际的绘制操作

#### 1.1.9 ShadowMap（阴影映射器）

- **作用**：实现阴影贴图技术
- **功能**：
  - 管理深度缓冲和帧缓冲对象
  - 生成光源空间变换矩阵
  - 支持深度渲染和阴影计算

## 第二部分：相机系统架构详解

### 2.1 相机系统概述

相机系统是3D图形渲染的核心组件之一，负责定义观察者的位置、方向和视野。本项目中的相机系统采用球面坐标系实现，支持多种控制方式。

### 2.2 球面坐标系实现

相机位置通过球面坐标系计算：

```cpp
void Camera::updateCamera()
{
    float eyex = radius * cos(upAngle * M_PI / 180.0) * sin(rotateAngle * M_PI / 180.0);
    float eyey = radius * sin(upAngle * M_PI / 180.0);
    float eyez = radius * cos(upAngle * M_PI / 180.0) * cos(rotateAngle * M_PI / 180.0);

    eye = glm::vec4(eyex, eyey, eyez, 1.0) + eyeOffset;
    at = glm::vec4(0.0, 0.0, 0.0, 1.0) + atOffset;
}
```

### 2.3 视图矩阵计算

使用`lookAt`函数计算视图矩阵：

```cpp
glm::mat4 Camera::lookAt(const glm::vec4& eye, const glm::vec4& at, const glm::vec4& up)
{
    glm::vec4 n = glm::normalize(eye - at);
    glm::vec3 up_3 = up;
    glm::vec3 n_3 = n;
    glm::vec4 u = glm::normalize(glm::vec4(glm::cross(up_3, n_3), 0.0));
    glm::vec3 u_3 = u;
    glm::vec4 v = glm::normalize(glm::vec4(glm::cross(n_3, u_3), 0.0));

    glm::vec4 t = glm::vec4(0.0, 0.0, 0.0, 1.0);
    glm::mat4 c = glm::mat4(u, v, n, t);

    glm::mat4 p = glm::mat4(1.0f);
    p[0].w = -(eye.x);
    p[1].w = -(eye.y);
    p[2].w = -(eye.z);

    glm::mat4 view = p * c;
    return view;
}
```

### 2.4 键盘控制机制

相机支持多种键盘控制方式：

1. **球面坐标控制**：
   - `U`/`Shift+U`：改变方位角（水平旋转）
   - `I`/`Shift+I`：改变极角（垂直旋转）
   - `O`/`Shift+O`：改变半径（缩放距离）

2. **自由移动控制**：
   - `W`/`S`：前后移动
   - `A`/`D`：左右移动

3. **重置控制**：
   - `Space`：重置所有参数到初始状态

## 第三部分：层级建模系统架构详解

### 3.1 层级建模系统概述

层级建模系统是本项目的核心架构之一，它实现了复杂的父子关系，使得天体系统能够正确地进行自转和公转。该系统由`TransformNode`、`SceneObject`、`CelestialObject`和`HierarchyManager`四个类协同工作。

### 3.2 TransformNode类详解

`TransformNode`是层级建模系统的基础类，提供了变换矩阵的计算和层级关系管理。

#### 3.2.1 变换矩阵计算

局部变换矩阵的计算：

```cpp
glm::mat4 TransformNode::getLocalTransform() const {
    if (localTransformDirty) {
        const_cast<TransformNode*>(this)->localTransform = glm::mat4(1.0f);
        const_cast<TransformNode*>(this)->localTransform = glm::translate(localTransform, position);
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
        const_cast<TransformNode*>(this)->localTransform = glm::scale(localTransform, scale);
        const_cast<TransformNode*>(this)->localTransformDirty = false;
    }
    return localTransform;
}
```

全局变换矩阵的计算：

```cpp
glm::mat4 TransformNode::getGlobalTransform() const {
    if (globalTransformDirty) {
        glm::mat4 local = getLocalTransform();

        if (parent) {
            const_cast<TransformNode*>(this)->globalTransform = parent->getGlobalTransform() * local;
        } else {
            const_cast<TransformNode*>(this)->globalTransform = local;
        }

        const_cast<TransformNode*>(this)->globalTransformDirty = false;
    }
    return globalTransform;
}
```

### 3.3 CelestialObject类详解

`CelestialObject`是专门用于天体的类，实现了自转和公转逻辑：

自转和公转的更新逻辑：

```cpp
void CelestialObject::update(float deltaTime) {
    // 更新自转
    float adjustedRotationSpeed = rotationSpeed * g_rotation_speed_base;
    glm::vec3 currentRotation = getRotation();
    currentRotation += rotationAxis * adjustedRotationSpeed * deltaTime;
    setRotation(currentRotation);

    // 更新公转
    float adjustedOrbitSpeed = orbitSpeed * g_revolution_speed_base;
    if (orbitRadius > 0.0f && getParent() != nullptr) {
        orbitAngle += adjustedOrbitSpeed * deltaTime;
        
        glm::vec3 orbitPosition;
        orbitPosition.x = orbitRadius * cos(orbitAngle);
        orbitPosition.z = orbitRadius * sin(orbitAngle);
        orbitPosition.y = 0.0f;
        
        setPosition(orbitPosition);
    }

    // 更新变换矩阵
    updateTransform();

    // 递归更新子节点
    for (auto& child : getChildren()) {
        auto celestialChild = std::dynamic_pointer_cast<CelestialObject>(child);
        if (celestialChild) {
            celestialChild->update(deltaTime);
        }
    }
}
```

### 3.4 HierarchyManager类详解

`HierarchyManager`负责管理整个层级结构：

更新和渲染流程：

```cpp
void HierarchyManager::update(float deltaTime) {
    for (auto& obj : rootObjects) {
        obj->update(deltaTime);
    }
}

void HierarchyManager::render(MeshPainter* painter, Light* light, Camera* camera, const glm::mat4& lightSpaceMatrix) {
    for (auto& obj : rootObjects) {
        obj->render(painter, light, camera, lightSpaceMatrix);
    }
}
```

## 第四部分：渲染流程详解（阴影渲染部分）

### 4.1 渲染流程概述

本项目的渲染流程采用两趟渲染技术实现阴影效果：

1. **第一趟**：深度渲染（从光源视角）
2. **第二趟**：正常渲染（从相机视角，使用阴影贴图）

### 4.2 ShadowMap类详解

`ShadowMap`类负责管理阴影贴图的创建和使用：

#### 4.2.1 光源空间变换矩阵

```cpp
glm::mat4 ShadowMap::getLightSpaceMatrix(const glm::vec3& cameraPosition) {
    float near_plane = 0.1f;
    float far_plane = 100.0f;
    float fov = 120.0f;
    float aspect = 1.0f;

    // 透视投影矩阵
    glm::mat4 lightProjection = glm::perspective(glm::radians(fov), aspect, near_plane, far_plane);

    // 光源位置（太阳在原点）
    glm::vec3 lightPos = getLightPosition();

    // 计算从光源看向相机的视图矩阵
    glm::vec3 target = cameraPosition - lightPos;
    if (glm::length(target) < 0.0001f) {
        target = glm::vec3(0.0f, 0.0f, 1.0f);
    } else {
        target = glm::normalize(target);
    }

    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    if (glm::abs(glm::dot(target, up)) > 0.9999f) {
        up = glm::vec3(1.0f, 0.0f, 0.0f);
    }

    glm::mat4 lightView = glm::lookAt(lightPos, lightPos + target, up);

    lightSpaceMatrix = lightProjection * lightView;
    return lightSpaceMatrix;
}
```

### 4.3 深度渲染阶段

深度渲染阶段从光源视角渲染场景，生成深度贴图：

```cpp
// 第一趟：从光源视角渲染深度图
void display() {
    // 获取相机位置
    glm::vec3 cameraPosition = glm::vec3(camera->eye);
    glm::mat4 lightSpaceMatrix = shadowMap->getLightSpaceMatrix(cameraPosition);

    // 绑定阴影贴图进行深度渲染
    shadowMap->bindForDepthRendering();

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // 渲染除太阳外的所有天体到深度贴图
    if (hierarchyManager) {
        hierarchyManager->renderForDepth(painter, lightSpaceMatrix);
    } else {
        painter->drawMeshesForDepth(light, lightSpaceMatrix);
    }

    shadowMap->bindForShadowCalculation();
}
```

### 4.4 正常渲染阶段

正常渲染阶段使用深度贴图计算阴影：

```cpp
// 第二趟：正常渲染场景，使用阴影贴图
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);

// 获取光源空间变换矩阵
glm::vec3 cameraPosition = glm::vec3(camera->eye);
glm::mat4 lightSpaceMatrix = shadowMap->getLightSpaceMatrix(cameraPosition);

// 传递阴影贴图给着色器
glActiveTexture(GL_TEXTURE1);
glBindTexture(GL_TEXTURE_2D, shadowMap->getDepthTexture());

// 渲染场景
if (hierarchyManager) {
    hierarchyManager->render(painter, light, camera, lightSpaceMatrix);
} else {
    painter->drawMeshes(light, camera);
}
```

### 4.5 阴影计算着色器

**顶点着色器**：

```glsl
#version 330 core
in vec3 vPosition;
in vec3 vColor;
in vec3 vNormal;
in vec2 vTexture;

out vec3 position;
out vec3 normal;
out vec2 texCoord;
out vec4 fragPosLightSpace; // 用于阴影计算的片段位置

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix;

void main()
{
    vec4 worldPos = model * vec4(vPosition, 1.0);
    gl_Position = projection * view * worldPos;

    position = vec3(worldPos.xyz);
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    normal = normalize(normalMatrix * vNormal);
    texCoord = vTexture;

    // 计算用于阴影计算的片段位置
    fragPosLightSpace = lightSpaceMatrix * worldPos;
}
```

**片元着色器**：

```glsl
#version 330 core
in vec3 position;
in vec3 normal;
in vec2 texCoord;
in vec4 fragPosLightSpace;

uniform bool isSun;
uniform sampler2D shadowMap;

out vec4 fColor;

float ShadowCalculation(vec4 fragPosLightSpace)
{
    // 透视除法
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    // 将坐标从[-1,1]转换到[0,1]
    projCoords = projCoords * 0.5 + 0.5;

    float currentDepth = projCoords.z;
    float bias = 0.0005;

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    
    // PCF（Percentage Closer Filtering）实现
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;

    // 检查片段是否在光空间视锥体外
    if(projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || 
       projCoords.y < 0.0 || projCoords.y > 1.0) {
        shadow = 0.0;
    }

    return shadow;
}

void main()
{
    vec4 texColor = texture(texture, texCoord);

    float shadow = 0.0;
    if (!isSun) {
        shadow = ShadowCalculation(fragPosLightSpace);
    }

    vec3 result = texColor.rgb * (1.0 - shadow * 0.5);
    fColor = vec4(result, texColor.a);
}
```

### 4.6 阴影渲染的关键技术

1. **深度贴图技术**：从光源视角渲染场景，存储深度信息
2. **光源空间变换**：将世界坐标转换到光源空间
3. **PCF过滤**：使用百分比更接近过滤技术平滑阴影边缘
4. **偏移技术**：防止阴影痤疮（shadow acne）
5. **视锥体检查**：确保只对在光源视锥体内的片段应用阴影

### 4.7 阴影渲染优化

1. **避免太阳阴影**：太阳作为光源不接受阴影
2. **动态视锥体调整**：根据相机位置动态调整光源视锥体
3. **脏标记机制**：避免不必要的阴影计算
4. **纹理采样优化**：使用PCF减少阴影锯齿

**通过这种两趟渲染技术，项目成功实现了太阳系中天体之间的阴影效果，增强了场景的真实感和视觉效果。**
