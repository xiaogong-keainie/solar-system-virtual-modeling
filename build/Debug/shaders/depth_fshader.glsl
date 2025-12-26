#version 330 core

// 深度渲染片元着色器
out vec4 FragColor;

void main()
{
    // 由于深度缓冲会自动处理深度值，这里不需要输出颜色
    FragColor = vec4(1.0);
}