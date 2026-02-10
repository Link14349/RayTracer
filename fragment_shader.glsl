#version 410 core
out vec4 FragColor;
uniform vec2 u_resolution;
uniform float u_time;

struct Sphere {
    vec3 center;
    float radius;
    vec3 color;
};

float intersect(vec3 ro, vec3 rd, Sphere s) {
    vec3 oc = ro - s.center;
    float b = dot(oc, rd);
    float c = dot(oc, oc) - s.radius * s.radius;
    float h = b * b - c;
    if (h < 0.0) return -1.0;
    return -b - sqrt(h);
}

void main() {
    vec2 uv = (gl_FragCoord.xy - 0.5 * u_resolution.xy) / u_resolution.y;
    
    vec3 ro = vec3(0.0, 0.5, 4.0); // 射线起点
    vec3 rd = normalize(vec3(uv, -1.2)); // 射线方向

    Sphere spheres[2];
    spheres[0] = Sphere(vec3(sin(u_time)*1.5, 0.0, -1.0), 1.0, vec3(0.2, 0.2, 0.2));
    spheres[1] = Sphere(vec3(0.0, -101.0, 0.0), 100.0, vec3(0.6, 0.8, 0.2));

    vec3 finalColor = vec3(0.0);
    vec3 reflectionWeight = vec3(1.0); // 反射权重（衰减）

    // 追踪 5 次反射
    for(int bounce = 0; bounce < 5; bounce++) {
        float tNear = 1e10;
        int hitIdx = -1;

        for(int i = 0; i < 2; i++) {
            float t = intersect(ro, rd, spheres[i]);
            if(t > 0.0 && t < tNear) {
                tNear = t;
                hitIdx = i;
            }
        }

        if(hitIdx != -1) {
            vec3 pos = ro + tNear * rd;
            vec3 norm = normalize(pos - spheres[hitIdx].center);
            vec3 lightDir = normalize(vec3(5.0, 5.0, 5.0));
            
            float diff = max(dot(norm, lightDir), 0.1);
            
            // 混合当前颜色
            finalColor += reflectionWeight * (spheres[hitIdx].color * diff);
            
            // 更新射线：准备下一次反射
            reflectionWeight *= 0.5;      // 每次反射能量减半
            ro = pos + norm * 0.001;     // 偏移一点点，防止自相交
            rd = reflect(rd, norm);      // 计算反射向量
        } else {
            // 没击中物体，击中天空
            finalColor += reflectionWeight * (vec3(0.5, 0.7, 0.9) - rd.y * 0.5);
            break; 
        }
    }

    FragColor = vec4(pow(finalColor, vec3(0.4545)), 1.0);
}