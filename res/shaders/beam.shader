#shader vertex
#version 330 core
layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec2 a_TexCoord;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec2 v_TexCoord;

void main() {
    v_TexCoord = a_TexCoord;
    gl_Position = u_Projection * u_View * u_Model * vec4(a_Position, 1.0);
}

#shader fragment
#version 330 core
in vec2 v_TexCoord;
out vec4 FragColor;

uniform sampler2D u_BeamTex;

void main() {
    vec4 color = texture(u_BeamTex, v_TexCoord);
    if (color.a < 0.05) discard; // przezroczystość na krawędziach
    FragColor = vec4(color.rgb, 1.0f); // półprzezroczysty promień
    //FragColor = vec4(1, 0, 0, 1);
    //FragColor = color;
}
