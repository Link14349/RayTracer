#ifndef __CAMERA_H__
#define __CAMERA_H__

class Camera {
public:
    Camera() : pos(0.0, 0.5, 4), phi(0), theta(0), psi(0) { }

    glm::mat2 rotatePsi() const {
        return glm::mat2(cos(psi), -sin(psi),
                         sin(psi), cos(psi));
    }
    glm::mat3 transform() const {
        float c3 = cos(psi), s3 = sin(-psi);
        float c2 = cos(theta), s2 = sin(theta);
        float c1 = cos(phi), s1 = sin(phi);

        // 注意: opengl的行列是反转的!
        glm::mat3 R_z = glm::mat3(c3, s3, 0,
                                  -s3, c3, 0,
                                  0, 0, 1);
        glm::mat3 R_x = glm::mat3(1, 0, 0,
                                  0, c2, s2,
                                  0, -s2, c2);
        glm::mat3 R_y = glm::mat3(c1, 0, -s1,
                                  0, 1, 0,
                                  s1, 0, c1);
        return R_y * R_x * R_z;
    }
// private:
    glm::vec3 pos;
    float phi, theta, psi;// Euler angles
};

#endif // __CAMERA_H__