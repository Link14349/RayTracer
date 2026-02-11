#version 410 core
out vec4 FragColor;
uniform vec2 u_resolution;
uniform sampler2DArray u_textures;

struct Sphere {
    int textureId;
    float radius;
    float n;
    float reflectivity;
    vec3 pos;
    vec3 color;
    mat3 transform;
};
uniform int sphereLen;
uniform samplerBuffer sphereBuffer;
// layout (std140) uniform SphereBuffer {
//     Sphere spheres[32]; // 总计 320 bytes
// } u_data;
Sphere getSphere(int index) {
    int base = index * 6; // 每个 Sphere 占 64 字节 = 4 个 vec4
    vec4 d1 = texelFetch(sphereBuffer, base + 0);
    vec4 d2 = texelFetch(sphereBuffer, base + 1);
    vec4 d3 = texelFetch(sphereBuffer, base + 2);

    Sphere s;
    s.textureId = floatBitsToInt(d1.x);
    s.radius = d1.y;
    s.n = d1.z;
    s.reflectivity = d1.w;
    s.pos = d2.xyz;
    s.color = d3.xyz;

    s.transform = mat3(
        texelFetch(sphereBuffer, base + 3).xyz,// 第一列
        texelFetch(sphereBuffer, base + 4).xyz,// 第二列
        texelFetch(sphereBuffer, base + 5).xyz// 第三列
    );
    return s;
}

uniform vec3 u_cameraPos;
uniform mat3 transform;// 旋转变换矩阵

vec2 getSphereUV(mat3 t, vec3 normal) {
    // 使用反正切和反余弦函数求出极坐标
    // normal 是交点相对于球心的法向量
    normal = t * normal;
    float u = atan(normal.x, normal.z) / (2.0 * 3.1415926) + 0.5;
    float v = asin(normal.y) / 3.1415926 + 0.5;
    return vec2(u, -v);
}

bool inside = false;
bool reflected = false;

// 迭代光线
vec3 transmission(vec3 rd, vec3 norm, float n) {
    reflected = false;
    float c = dot(rd, norm);
    vec3 para = normalize(rd - c * norm);
    float s = sqrt(1 - c * c);
    if (n * s > 1) {
        reflected = true;
        return reflect(rd, norm);
    }
    return n * s * para - sqrt(1 - n * n * s * s) * norm;
}

float intersectSphere(vec3 ro, vec3 rd, Sphere s) {
    vec3 oc = s.pos - ro;
    float b = dot(oc, rd);
    float c = dot(oc, oc) - s.radius * s.radius;
    float h = b * b - c;
    if (h < 0.0) {
        inside = false;
        return -1.0;
    }
    if (c < 0) {
        inside = true;
        return b + sqrt(h);
    }
    inside = false;
    return b - sqrt(h);
}

void main() {
    vec2 uv = (gl_FragCoord.xy - 0.5 * u_resolution.xy) / u_resolution.y;
    
    vec3 ro = u_cameraPos; // 射线起点
    vec3 rd = transform * normalize(vec3(uv, -1.2)); // 射线方向
    // vec3 rd = normalize(vec3(uv, -sqrt(1.0 - dot(uv, uv)))); // 射线方向

    // Sphere spheres[2];
    // spheres[0] = Sphere(1, 1.0, -1, 0, vec3(0, 0.0, -1.0), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));
    // spheres[1] = Sphere(0, 3.0, -1, 0.5, vec3(0.0, -5.0, -1), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));

    // int sphereLen = 2;
    // int sphereLen = SphereData.spheres.length();

    vec3 finalColor = vec3(0.0);
    vec3 reflectionWeight = vec3(1.0); // 反射权重(衰减)

    // 追踪 5 次反射
    for(int bounce = 0; bounce < 5; bounce++) {
        float tNear = 1e10;
        int hitIdx = -1;

        for(int i = 0; i < sphereLen; i++) {
            float t = intersectSphere(ro, rd, getSphere(i));
            if(t > 0.0 && t < tNear) {
                tNear = t;
                hitIdx = i;
            }
        }

        Sphere object = getSphere(hitIdx);

        if(hitIdx != -1) {
            vec3 pos = ro + tNear * rd;
            vec3 norm = normalize(pos - object.pos);
            vec3 objectColor;
            if (object.textureId == -1) {
                objectColor = object.color;
            } else {
                vec2 uv = getSphereUV(object.transform, norm);
                objectColor = texture(u_textures, vec3(uv, float(object.textureId))).rgb;
            }

            vec3 lightDir = normalize(vec3(5.0, 0, 0));
            float diff = max(dot(norm, lightDir), 0.05);
            
            // 混合当前颜色
            finalColor += reflectionWeight * (objectColor * diff);
            
            // 更新射线：准备下一次反射
            reflectionWeight *= object.reflectivity;// 衰减
            
            if (object.n == -1) {
                rd = reflect(rd, norm);
                ro = pos + norm * 0.001;// 偏移一点点，防止自相交
            } else {
                if (inside) {
                    rd = transmission(rd, -norm, 1 / object.n);
                    if (reflected) {
                        ro = pos - norm * 0.001;
                    } else {
                        ro = pos + norm * 0.001;
                    }
                } else {
                    rd = transmission(rd, norm, object.n);
                    ro = pos - norm * 0.001;
                }
            }
        } else {
            // 没击中物体，击中天空
            finalColor += reflectionWeight * (vec3(0.1, 0.1, 0.1) * (rd.y * 0.5 + 0.5));
            break; 
        }
    }

    FragColor = vec4(pow(finalColor, vec3(0.4545)), 1.0);
}