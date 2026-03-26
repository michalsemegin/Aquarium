#shader vertex

#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTex;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec2 v_TexCoord;
out vec3 v_FragPos;

void main() {
    vec4 worldPos = u_Model * vec4(aPos, 1.0);
    v_FragPos = vec3(worldPos);
    v_TexCoord = aTex;
    gl_Position = u_Projection * u_View * worldPos;
}

#shader fragment

#version 330 core

in vec2 v_TexCoord;
in vec3 v_FragPos;

uniform sampler2D u_Texture;
uniform vec3 u_CameraPos;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(u_Texture, v_TexCoord);

    // Fog effect
    float distance = length(v_FragPos - u_CameraPos);
    float fogStart = 5.0;
    float fogEnd = 20.0;
    float fogFactor = clamp((distance - fogStart) / (fogEnd - fogStart), 0.0, 1.0);
    vec3 fogColor = vec3(0.0, 0.2, 0.3); // underwater fog

    vec3 finalColor = mix(texColor.rgb, fogColor, fogFactor);
    FragColor = vec4(finalColor, texColor.a);
}
