#version 410 core
out vec4 FragColor;
uniform vec2 u_resolution;
uniform sampler2D u_texture;
uniform sampler2DArray u_textures;

struct Sphere {
    int textureId;
    float radius;
    float n;
    float reflectivity;
    vec3 pos;   // 自动对齐到 16 字节
    vec3 euler; // 自动对齐到 16 字节
    vec3 color; // 自动对齐到 16 字节
};
// layout(std430, binding = 0) buffer SceneData {
//     Sphere spheres[];
// };

uniform vec3 u_cameraPos;
uniform mat3 transform;// 旋转变换矩阵

vec2 getSphereUV(vec3 normal) {
    // 使用反正切和反余弦函数求出极坐标
    // normal 是交点相对于球心的法向量
    float u = atan(normal.x, normal.z) / (2.0 * 3.1415926) + 0.5;
    float v = asin(normal.y) / 3.1415926 + 0.5;
    return vec2(u, -v);
}

float intersectSphere(vec3 ro, vec3 rd, Sphere s) {
    vec3 oc = ro - s.pos;
    float b = dot(oc, rd);
    float c = dot(oc, oc) - s.radius * s.radius;
    float h = b * b - c;
    if (h < 0.0) return -1.0;
    return -b - sqrt(h);
}

void main() {
    vec2 uv = (gl_FragCoord.xy - 0.5 * u_resolution.xy) / u_resolution.y;
    
    vec3 ro = u_cameraPos; // 射线起点
    vec3 rd = transform * normalize(vec3(uv, -1.2)); // 射线方向
    // vec3 rd = normalize(vec3(uv, -sqrt(1.0 - dot(uv, uv)))); // 射线方向

    Sphere spheres[2];
    spheres[0] = Sphere(0, 1.0, -1, 0, vec3(0, 0.0, -1.0), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));
    spheres[1] = Sphere(0, 100.0, -1, 0.5, vec3(0.0, -101.0, 0.0), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));

    int sphereLen = 2;
    // int sphereLen = spheres.length();

    vec3 finalColor = vec3(0.0);
    vec3 reflectionWeight = vec3(1.0); // 反射权重（衰减）

    // 追踪 5 次反射
    for(int bounce = 0; bounce < 5; bounce++) {
        float tNear = 1e10;
        int hitIdx = -1;

        for(int i = 0; i < sphereLen; i++) {
            float t = intersectSphere(ro, rd, spheres[i]);
            if(t > 0.0 && t < tNear) {
                tNear = t;
                hitIdx = i;
            }
        }

        if(hitIdx != -1) {
            vec3 pos = ro + tNear * rd;
            vec3 norm = normalize(pos - spheres[hitIdx].pos);
            vec3 objectColor;
            if (spheres[hitIdx].textureId == -1) {
                objectColor = spheres[hitIdx].color;
            } else {
                vec2 texUV = getSphereUV(norm);
                objectColor = texture(u_texture, texUV).rgb;
            }

            vec3 lightDir = normalize(vec3(10.0, 5.0, 0));
            
            float diff = max(dot(norm, lightDir), 0.05);
            
            // 混合当前颜色
            finalColor += reflectionWeight * (objectColor * diff);
            
            // 更新射线：准备下一次反射
            reflectionWeight *= spheres[hitIdx].reflectivity;      // 每次反射能量减半
            ro = pos + norm * 0.001;     // 偏移一点点，防止自相交
            rd = reflect(rd, norm);      // 计算反射向量
        } else {
            // 没击中物体，击中天空
            finalColor += reflectionWeight * (vec3(0.2, 0.3, 0.7) - rd.y * 0.5);
            break; 
        }
    }

    FragColor = vec4(pow(finalColor, vec3(0.4545)), 1.0);
}