#include "object.h"

glm::mat3 eulerMat3Inv(glm::vec3 euler) {// theta, phi, psi
    float c1 = cos(euler.z), s1 = sin(-euler.z);
    float c2 = cos(euler.x), s2 = sin(-euler.x);
    float c3 = cos(euler.y), s3 = sin(-euler.y);
    glm::mat3 R_ypsi = glm::mat3(c1, 0, -s1,
                                0, 1, 0,
                                s1, 0, c1);
    glm::mat3 R_xtheta = glm::mat3(1, 0, 0,
                                0, c2, s2,
                                0, -s2, c2);
    glm::mat3 R_yphi = glm::mat3(c3, 0, -s3,
                                0, 1, 0,
                                s3, 0, c3);

    return R_ypsi * R_xtheta * R_yphi;
}