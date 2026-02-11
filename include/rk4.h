#ifndef __RK4_H__
#define __RK4_H__ 

template <typename T>
class RK4 {
public:
    RK4(std::function<T(const T&, float)> f) : f(f) {}
    T operator()(T x, float t0, float t1, float epsilon = 0.002) {
        float t = t0, dt;
        bool brk = false;
        dt = 0.0002;
        while (true) {
            T k1, k2, k3, k4;
            k1 = f(x, t);
            // dt = epsilon / (k1 / x).max();
            if (dt > t1 - t) {
                dt = t1 - t;
                brk = true;
            }
            k2 = f(x + k1 * dt / 2, t + dt / 2);
            k3 = f(x + k2 * dt / 2, t + dt / 2);
            k4 = f(x + k3 * dt, t + dt);

            x += dt * (k1 + 2 * k2 + 2 * k3 + k4) / 6;
            t += dt;

            if (brk)
                break;
        }
        return x;
    }
private:
    std::function<T(const T&, float)> f;
};

class Dir {
public:
    Dir(float t = 0, float p = 0, float ps = 0, float dt = 0, float dp = 0, float dps = 0) : phi(p), theta(t), psi(ps), dphi(dp), dtheta(dt), dpsi(dps) {} 
    float theta, phi, psi;
    float dtheta, dphi, dpsi;
    float max() {
        return std::max(std::max(std::max(dphi, dtheta), dpsi), std::max(std::max(phi, theta), psi));
    }
    Dir operator*(float k) const {
        return Dir(theta * k, phi * k, psi * k, dtheta * k, dphi * k, dpsi * k);
    }
    Dir operator+(const Dir& dir) const {
        return Dir(theta + dir.theta, phi + dir.phi, psi + dir.psi, dtheta + dir.dtheta, dphi + dir.dphi, dpsi + dir.dpsi);
    }
    Dir operator/(const Dir& dir) const {
        return Dir(theta / dir.theta, phi / dir.phi, psi / dir.psi, dtheta / dir.dtheta, dphi / dir.dphi, dpsi / dir.dpsi);
    }
    Dir& operator+=(const Dir& dir) {
        theta += dir.theta;
        phi += dir.phi;
        psi += dir.psi;
        dtheta += dir.dtheta;
        dphi += dir.dphi;
        dpsi += dir.dpsi;
        return *this;
    }
};

Dir operator*(float k, const Dir& dir) {
    return Dir(dir.theta * k, dir.phi * k, dir.psi * k, dir.dtheta * k, dir.dphi * k, dir.dpsi * k);
}

RK4<Dir> rk4([](const Dir& dir, float t) {
    float c = cos(dir.psi), s = sin(dir.psi);
    Dir state(dir.dtheta, dir.dphi, -sin(dir.theta) * dir.dphi);
    state.dtheta = -state.psi * cos(dir.theta) * dir.dphi;
    state.dphi = state.dpsi * dir.dtheta / cos(dir.theta) + tan(dir.theta) * dir.dtheta * dir.dphi;
    return state;
});

#endif