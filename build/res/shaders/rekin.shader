#shader vertex
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec2 a_TexCoord;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec3 v_Normal;
out vec3 v_FragPos;
out vec2 v_TexCoord;

void main() {
    vec4 worldPosition = u_Model * vec4(a_Position, 1.0);
    v_FragPos = vec3(worldPosition);
    v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
    v_TexCoord = a_TexCoord;
    gl_Position = u_Projection * u_View * worldPosition;
}



#shader fragment
#version 330 core

in vec3 v_Normal;
in vec3 v_FragPos;
in vec2 v_TexCoord;

out vec4 FragColor;

uniform vec3 u_LightDir = normalize(vec3(0.5, 1.0, 0.3));
uniform vec3 u_ViewPos = vec3(0.0, 0.0, 10.0);
uniform sampler2D u_Texture;

void main() {
    vec3 normal = normalize(v_Normal);
    vec3 lightDir = normalize(-u_LightDir);

    // Phong lighting
    float diff = max(dot(normal, lightDir), 0.0);

    vec3 viewDir = normalize(u_ViewPos - v_FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    //vec3 texColor = vec3(1.0, 0.2, 0.2);
    vec3 texColor = texture(u_Texture, v_TexCoord).rgb;

    vec3 ambient = 0.2 * texColor;
    vec3 diffuse = 0.5 * diff * texColor;
    vec3 specular = 0.3 * spec * vec3(1.0);

    vec3 finalColor = ambient + diffuse + specular;
    FragColor = vec4(finalColor, 1.0);
}
