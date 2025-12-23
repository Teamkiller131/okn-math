# okn-math (OmniKillerNexus Math Module)

`okn-math` 是 **OmniKillerNexus** 的数学子模块，提供向量/矩阵/四元数、几何体相交、插值与随机、颜色空间转换等基础能力，供渲染、物理、动画等模块复用。

## 功能范围
- **algebra**：`vec2/3/4`、`mat2/3/4`、`quat`、`transform` 等线性代数基础。
- **geometry**：`aabb/obb/sphere/plane/ray/triangle/frustum`，相交测试与包围盒合并/扩展。
- **numeric**：插值（lerp/slerp/bezier/catmull-rom）、easing、噪声、随机。
- **color**：颜色表示与 sRGB↔Linear 等色彩空间转换。
- **common**：常量、traits、类型别名。
- **simd**：SIMD 抽象/向量（按需启用）。
- **util**：近似比较、哈希、格式化等工具。

## 目录结构
```
include/okn/math/
  algebra/       mat2.hpp mat3.hpp mat4.hpp quat.hpp transform.hpp vec2.hpp vec3.hpp vec4.hpp
  color/         color.hpp color_space.hpp
  common/        constants.hpp traits.hpp types.hpp
  geometry/      aabb.hpp bounds.hpp frustum.hpp intersection.hpp obb.hpp plane.hpp ray.hpp sphere.hpp triangle.hpp
  numeric/       easing.hpp interpolation.hpp noise.hpp random.hpp
  simd/          simd_base.hpp simd_vec4.hpp
  util/          compare.hpp format.hpp hash.hpp

src/
  algebra/       mat2.cpp mat3.cpp mat4.cpp quat.cpp transform.cpp vec2.cpp vec3.cpp vec4.cpp
  color/         color.cpp color_space.cpp
  common/        traits.cpp
  geometry/      aabb.cpp bounds.cpp frustum.cpp intersection.cpp obb.cpp plane.cpp ray.cpp sphere.cpp triangle.cpp
  numeric/       easing.cpp interpolation.cpp noise.cpp random.cpp
  simd/          simd_base.cpp simd_vec4.cpp
  util/          compare.cpp format.cpp hash.cpp

samples/         # 示例（占位）
tests/           # 单测（占位）
CMakeLists.txt
```

## 构建
```bash
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build . -j
```

## 约定
- C++23
- 保持头文件轻量；重型实现/第三方依赖放在 cpp 层
- 默认纯数学实现，可按需启用 SIMD 优化