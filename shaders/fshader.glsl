#version 330 core

// 光源结构体
struct Light{
	vec4 ambient;
	vec4 diffuse;
	vec4 specular;

	vec3 position; // 光源位置（用于点光源）
    // 光源衰减参数
    float constant; // 常数项
    float linear;	// 一次项
    float quadratic;// 二次项

};

// ????????????
struct Material{
	vec4 ambient;
	vec4 diffuse;
	vec4 specular;

	float shininess;
};

in vec3 position;
in vec3 normal;
in vec2 texCoord;
in vec4 fragPosLightSpace; // ?????????????????

// ????
uniform vec3 eye_position;
// ??
uniform Light light;
// ????
uniform Material material;

uniform int isShadow;
// 是否是太阳（如果是太阳则不应用阴影）
uniform bool isSun;
// ????
uniform sampler2D texture;
// ????
uniform sampler2D shadowMap;

out vec4 fColor;

// 阴影计算
float ShadowCalculation(vec4 fragPosLightSpace)
{
    // 透视除法
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    // 将坐标从[-1,1]转换到[0,1]
    projCoords = projCoords * 0.5 + 0.5;

    // 获取当前片段的深度值
    float currentDepth = projCoords.z;

    // 防止阴影痤疮
    // 对于点光源，我们需要根据法线方向计算偏移
    float bias = 0.0005;

    // 计算阴影
    float shadow = 0.0;
    // 实现PCF（Percentage Closer Filtering）以平滑阴影边缘
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0); // 获取纹理像素大小
    int sampleCount = 3; // 3x3采样核
    float offset = float(sampleCount - 1) / 2.0;
    
    // 对周围的多个采样点进行采样
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    // 平均所有采样结果
    shadow /= 9.0; // 3x3采样核共有9个采样点

    // 检查片段是否在光空间视锥体外
    // 如果在视锥体外，不应用阴影
    if(projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) {
        shadow = 0.0; // 不在阴影贴图范围内的片段不应用阴影
    }

    return shadow;
}

void main()
{
	if (isShadow == 1) {
		fColor = vec4(0.0, 0.0, 0.0, 1.0);
	}
	else {
		vec4 texColor = texture( texture, texCoord );
		// 如果alpha值小于0.1，则丢弃片段（透明度处理）
		// if(texColor.a < 0.1) {
		// 	discard;
		// }

		// 计算阴影（如果不是太阳）
		float shadow = 0.0;
		if (!isSun) {
			shadow = ShadowCalculation(fragPosLightSpace);
		}

		// 应用阴影效果
		vec3 result = texColor.rgb * (1.0 - shadow * 0.5); // 减少50%的光照效果
		fColor = vec4(result, texColor.a);
	}
}
