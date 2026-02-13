#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 objectColor;
uniform float alpha;
uniform bool isEmissive;
uniform bool useTexture;
uniform sampler2D textureSampler;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;

uniform bool ledEnabled;
uniform vec3 ledPos;
uniform vec3 ledColor;

void main()
{
    vec3 color = objectColor;
    
    if (useTexture) {
        color = texture(textureSampler, TexCoord).rgb;
    }
    
    if (isEmissive) {
        FragColor = vec4(color, alpha);
        return;
    }
    
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * lightColor;
    
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    float specularStrength = 0.5;
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);
    vec3 specular = specularStrength * spec * lightColor;
    
    vec3 result = (ambient + diffuse + specular) * color;
    
    if (ledEnabled) {
        float ledDistance = length(ledPos - FragPos);
        float ledAttenuation = 1.0 / (1.0 + 0.09 * ledDistance + 0.032 * ledDistance * ledDistance);
        
        vec3 ledLightDir = normalize(ledPos - FragPos);
        float ledDiff = max(dot(norm, ledLightDir), 0.0);
        vec3 ledDiffuse = ledDiff * ledColor * ledAttenuation;
        
        vec3 ledHalfway = normalize(ledLightDir + viewDir);
        float ledSpec = pow(max(dot(norm, ledHalfway), 0.0), 32.0);
        vec3 ledSpecular = specularStrength * ledSpec * ledColor * ledAttenuation;
        
        result += (ledDiffuse + ledSpecular) * color;
    }
    
    FragColor = vec4(result, alpha);
}

