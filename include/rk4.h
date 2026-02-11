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

#endif