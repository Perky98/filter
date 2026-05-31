#ifndef KERNELS_HPP
#define KERNELS_HPP

#include <vector>
#include <string>

struct Kernel {
    int size;
    std::vector<float> weights;
    float divisor;
    std::string name;
};

inline Kernel make_blur_3x3() {
    return Kernel{
        3,
        {
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f
        },
        9.0f,
        "blur_3x3"
    };
}

inline Kernel make_gaussian_3x3() {
    return Kernel{
        3,
        {
            1.0f, 2.0f, 1.0f,
            2.0f, 4.0f, 2.0f,
            1.0f, 2.0f, 1.0f
        },
        16.0f,
        "gaussian_3x3"
    };
}

inline Kernel make_sharpen() {
    return Kernel{
        3,
        {
             0.0f, -1.0f,  0.0f,
            -1.0f,  5.0f, -1.0f,
             0.0f, -1.0f,  0.0f
        },
        1.0f,
        "sharpen"
    };
}

inline Kernel make_edge_detect() {
    return Kernel{
        3,
        {
            -1.0f, -1.0f, -1.0f,
            -1.0f,  8.0f, -1.0f,
            -1.0f, -1.0f, -1.0f
        },
        1.0f,
        "edge_detect"
    };
}

inline Kernel make_blur_5x5() {
    return Kernel{
        5,
        std::vector<float>(25, 1.0f),
        25.0f,
        "blur_5x5"
    };
}

inline Kernel make_blur_7x7() {
    return Kernel{
        7,
        std::vector<float>(49, 1.0f),
        49.0f,
        "blur_7x7"
    };
}

inline Kernel get_kernel_by_name(const std::string& name) {
    if (name == "blur_3x3")     return make_blur_3x3();
    if (name == "gaussian_3x3") return make_gaussian_3x3();
    if (name == "sharpen")      return make_sharpen();
    if (name == "edge_detect")  return make_edge_detect();
    if (name == "blur_5x5")     return make_blur_5x5();
    if (name == "blur_7x7")     return make_blur_7x7();
    return make_blur_3x3();  // default
}

#endif // KERNELS_HPP
