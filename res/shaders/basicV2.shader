#shader vertex
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec2 a_TexCoord;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec3 v_FragPos;
out vec3 v_Normal;
out vec2 v_TexCoord;

void main() {
    vec4 worldPos = u_Model * vec4(a_Position, 1.0);
    v_FragPos = vec3(worldPos);
    v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
    v_TexCoord = a_TexCoord;

    gl_Position = u_Projection * u_View * worldPos;
}

#shader fragment
#version 330 core

in vec3 v_FragPos;
in vec3 v_Normal;
in vec2 v_TexCoord;

out vec4 FragColor;

uniform vec3 u_LightPos;     // pozycja światła
uniform vec3 u_LightColor;   // kolor światła
uniform vec3 u_ViewPos;      // pozycja kamery
uniform sampler2D u_Texture; // tekstura

// parametry mgły
uniform vec3 u_FogColor = vec3(0.0, 0.2, 0.3);
uniform float u_FogStart = 5.0;
uniform float u_FogEnd = 20.0;

void main() {
    vec3 norm = normalize(v_Normal);
    vec3 lightDir = normalize(u_LightPos - v_FragPos);
    float diff = max(dot(norm, lightDir), 0.0);

    vec3 viewDir = normalize(u_ViewPos - v_FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    vec3 ambient = 0.2 * u_LightColor;
    vec3 diffuse = 0.5 * diff * u_LightColor;
    vec3 specular = 0.3 * spec * vec3(1.0);

    float distance = length(u_ViewPos - v_FragPos);
    float attenuation = 1.0 / (1.0 + 0.15 * distance + 0.05 * distance * distance);

    vec3 texColor = texture(u_Texture, v_TexCoord).rgb;
    vec3 finalColor = (ambient + diffuse + specular) * texColor * attenuation;

    // Fog blend
    float fogFactor = clamp((distance - u_FogStart) / (u_FogEnd - u_FogStart), 0.0, 1.0);
    vec3 foggedColor = mix(finalColor, u_FogColor, fogFactor);

    FragColor = vec4(foggedColor, 1.0);
}
