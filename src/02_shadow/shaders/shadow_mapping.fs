#version 450 core
precision mediump float;

out vec4 fColor;

in vec3 vPosition;
in vec3 vNormal;
in vec2 vTexCoord;
in vec4 vPositionLightSpace;

uniform vec3 uLightColor;
uniform vec3 uLightPos;
uniform vec3 uViewPos;

uniform sampler2D uDiffuseTexture;
uniform sampler2D uDepthTexture;

vec3 calculate_blinn_phong()
{
    vec3 normal = normalize(vNormal);
    // diffuse
    vec3 lightDir = normalize(uLightPos - vPosition);
    float d = max(dot(lightDir, normal), 0.0);
    vec3 diffuse = d * uLightColor;

    // specular
    vec3 viewDir = normalize(uViewPos - vPosition);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float s = pow(max(dot(halfwayDir, normal), 0.0), 64.0);
    vec3 specular = s * uLightColor;

    return diffuse + specular;
}

float calculate_shadow()
{
    vec3 projectedLightSpace = vPositionLightSpace.xyz / vPositionLightSpace.w;
    projectedLightSpace = projectedLightSpace * 0.5 + 0.5; // [-1, 1] to [0, 1]
    // float depth = texture(uDepthTexture, projectedLightSpace.xy).r;
    // float bias = 0.008;
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vPosition);
    float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);
    // return projectedLightSpace.z - bias > depth ? 1.0 : 0.0;
    float currentDepth = projectedLightSpace.z;
    // PCF
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(uDepthTexture, 0);
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(uDepthTexture, projectedLightSpace.xy + vec2(x, y) * texelSize).r; 
            shadow += currentDepth - bias > pcfDepth  ? 1.0 : 0.0;        
        }    
    }
    shadow /= 9.0;
    
    // keep the shadow at 0.0 when outside the far_plane region of the light's frustum.
    if(projectedLightSpace.z > 1.0)
        shadow = 0.0;

    return shadow;
}

void main()
{
    // sample texture
    vec3 color = texture(uDiffuseTexture, vTexCoord).rgb;
 
    // blinn-phong shading as always
    vec3 ambient = 0.3 * uLightColor;
    vec3 diffuse_specular = calculate_blinn_phong();

    // shadow from shadow map
    float shadow = calculate_shadow();

    vec3 lighting = (ambient + (1.0 - shadow) * diffuse_specular) * color;
    fColor = vec4(lighting, 1.0);
}