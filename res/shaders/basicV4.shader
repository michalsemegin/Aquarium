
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

uniform vec3 u_LightPos;
uniform vec3 u_LightColor;
uniform vec3 u_ViewPos;

uniform sampler2D u_Texture;
uniform sampler2D u_Caustics;
uniform float u_Time;

// Fog
uniform vec3 u_FogColor;
uniform float u_FogStart;
uniform float u_FogEnd;

void main() {
    // Model oświetlenia Phong'a
    vec3 norm = normalize(v_Normal);                             // znormalizowany wektor normalny
    vec3 lightDir = normalize(u_LightPos - v_FragPos);           // wektor do światła
    float diff = max(dot(norm, lightDir), 0.0);                  // diffuse factor

    // Odbicia
    vec3 viewDir = normalize(u_ViewPos - v_FragPos);             // kierunek kamery
    vec3 reflectDir = reflect(-lightDir, norm);                  // odbity wektor światła
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);  // błysk pod kątem

    // Składanie światła
    vec3 ambient = 0.2 * u_LightColor;           // stałe, niezależne od kierunki
    vec3 diffuse = 0.5 * diff * u_LightColor;    // zależne od kąta między powierzchnią a światłem
    vec3 specular = 0.3 * spec * vec3(1.0);      // błysk

    // Osłabienie wraz z odległością
    float distance = length(u_ViewPos - v_FragPos);
    float attenuation = 1.0 / (1.0 + 0.15 * distance + 0.05 * distance * distance);

    // Tekstury
    vec3 texColor = texture(u_Texture, v_TexCoord).rgb;
    vec3 baseColor = (ambient + diffuse + specular) * texColor * attenuation;

    // Ładny efekt na podłodze
    vec2 causticUV = v_FragPos.xz * 0.25 + vec2(u_Time * 0.1, 0.0); // animacja efektu na podłodze
    vec3 caustics = texture(u_Caustics, causticUV).rgb;
    baseColor += caustics * 0.3;

    // Mgła
    float fogFactor = clamp((distance - u_FogStart) / (u_FogEnd - u_FogStart), 0.0, 1.0);
    vec3 foggedColor = mix(baseColor, u_FogColor, fogFactor);

    FragColor = vec4(foggedColor, 1.0);
}
