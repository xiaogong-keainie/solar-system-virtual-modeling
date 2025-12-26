#version 330 core

// 顶点着色器
in vec3 vPosition;
in vec3 vColor;
in vec3 vNormal;
in vec2 vTexture;

// 顶点着色器输出
out vec3 position;
out vec3 normal;
out vec2 texCoord;
out vec4 fragPosLightSpace; // 用于阴影计算的片段位置

// 变换矩阵
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix; // 光源空间变换矩阵

void main()
{
	vec4 v1 = model * vec4(vPosition, 1.0);
	// 应用model矩阵后，需要进行透视除法得到实际位置
	vec4 v2 = vec4(v1.xyz / v1.w, 1.0);
	// 投影变换
	vec4 v3 = projection * view * v2;

	gl_Position = v3;

    position = vec3(v2.xyz);
    // 使用法线矩阵变换法线（模型矩阵的逆转置矩阵）
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    normal = normalize(normalMatrix * vNormal);
	texCoord = vTexture;

	// 计算用于阴影计算的片段位置 - 使用模型变换后的位置
	vec4 worldPos = model * vec4(vPosition, 1.0);
	fragPosLightSpace = lightSpaceMatrix * worldPos;
}
